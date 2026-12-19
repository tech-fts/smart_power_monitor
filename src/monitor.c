#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include "sensor.h"
#include "power.h"
#include "file.h"
#include <errno.h>
#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static volatile sig_atomic_t stop_requested;

static void request_stop(int signal_number)
{
    (void)signal_number;
    stop_requested = 1;
}

void update_statistics(ReadingStats *s, double value)
{
    if (!s || !isfinite(value)) return;
    if (s->count == 0) s->minimum = s->maximum = s->average = value;
    else {
        if (value < s->minimum) s->minimum = value;
        if (value > s->maximum) s->maximum = value;
        s->average += (value - s->average) / (double)(s->count + 1);
    }
    ++s->count;
}

MonitorConfig default_monitor_config(void)
{
    MonitorConfig config = {1.0, 0, "data/readings.csv", false,
                            {11.5, 13.5, 3.0, 30.0}};
    return config;
}

static int monotonic_seconds(double *seconds)
{
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return -1;
    *seconds = (double)now.tv_sec + (double)now.tv_nsec / 1e9;
    return 0;
}

/* Recompute remaining time after input, EOF, or interruptions. */
static int wait_until(double deadline, bool *watch_input)
{
    while (!stop_requested) {
        double now;
        if (monotonic_seconds(&now) != 0) return -1;
        double remaining = deadline - now;
        if (remaining <= 0) return 0;
        struct timeval timeout;
        timeout.tv_sec = (time_t)remaining;
        timeout.tv_usec = (suseconds_t)((remaining - timeout.tv_sec) * 1e6);
        fd_set input;
        FD_ZERO(&input);
        if (*watch_input) FD_SET(STDIN_FILENO, &input);
        int result = select(*watch_input ? STDIN_FILENO + 1 : 0,
                            &input, NULL, NULL, &timeout);
        if (result < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (result > 0 && *watch_input) {
            char buffer[128];
            ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));
            if (count == 0) *watch_input = false;
            else if (count < 0) {
                if (errno == EINTR) continue;
                return -1;
            } else for (ssize_t i = 0; i < count; ++i)
                if (buffer[i] == 'q' || buffer[i] == 'Q') stop_requested = 1;
        }
    }
    return 0;
}

static void print_statistics(const char *name, const char *unit, const ReadingStats *s)
{
    printf("%s min/max/avg: %.3f / %.3f / %.3f %s\n",
           name, s->minimum, s->maximum, s->average, unit);
}

int start_monitoring(const MonitorConfig *config)
{
    if (!config || !isfinite(config->interval_seconds) ||
        config->interval_seconds < 0.001 || config->interval_seconds > 86400 ||
        !alarm_thresholds_valid(&config->thresholds)) {
        fprintf(stderr, "Invalid monitoring configuration.\n");
        return 1;
    }
    if (mkdir("data", 0777) != 0 && errno != EEXIST) {
        perror("Create data directory");
        return 1;
    }
    FILE *csv = open_readings_csv(config->csv_path);
    if (!csv) { perror("Open CSV"); return 1; }
    stop_requested = 0;
    struct sigaction action = {0}, old_int, old_term;
    action.sa_handler = request_stop;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, &old_int) != 0) {
        perror("Install SIGINT handler"); fclose(csv); return 1;
    }
    if (sigaction(SIGTERM, &action, &old_term) != 0) {
        perror("Install SIGTERM handler");
        sigaction(SIGINT, &old_int, NULL); fclose(csv); return 1;
    }
    ReadingStats voltage = {0}, current = {0}, power_stats = {0};
    double energy_wh = 0, previous_power = 0, previous_time = 0, deadline;
    unsigned previous_alarms = ALARM_NONE;
    bool watch_input = true;
    int status = 0;
    if (monotonic_seconds(&deadline) != 0) {
        perror("Read monotonic clock"); status = 1; goto finish;
    }
    printf("=== Smart Power Monitor ===\nPress q + Enter or Ctrl+C to stop.\n");
    while (!stop_requested) {
        double now;
        if (monotonic_seconds(&now) != 0) {
            perror("Read monotonic clock"); status = 1; break;
        }
        SensorReading reading = simulate_sensor_reading();
        if (config->fault_mode) {
            /* Four samples: normal, high voltage/current, low voltage, recovery. */
            size_t phase = voltage.count % 4;
            reading.voltage = phase == 1 ? 15.0 : phase == 2 ? 10.0 : 12.5;
            reading.current = phase == 1 ? 5.0 : 2.0;
        }
        double power = calculate_power(reading.voltage, reading.current);
        unsigned alarms = evaluate_alarms(reading.voltage, reading.current, &config->thresholds);
        if (alarms & ALARM_INVALID_READING) {
            fprintf(stderr, "Invalid sensor reading.\n"); status = 1; break;
        }
        if (voltage.count) energy_wh += calculate_energy(previous_power, now - previous_time);
        if (write_reading_csv(csv, &reading, power, energy_wh, alarms) != 0) {
            perror("Write CSV"); status = 1; break;
        }
        update_statistics(&voltage, reading.voltage);
        update_statistics(&current, reading.current);
        update_statistics(&power_stats, power);
        char timestamp[32] = "unavailable", alarm_text[128];
        struct tm *local = localtime(&reading.timestamp);
        if (local) strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", local);
        format_alarms(alarms, alarm_text, sizeof(alarm_text));
        printf("\nSample: %zu  Time: %s\nVoltage: %.2f V\nCurrent: %.2f A\n"
               "Power: %.2f W\nEnergy: %.9f kWh\nStatus: %s\nAlarm: %s\n",
               voltage.count, timestamp, reading.voltage, reading.current, power,
               energy_wh / 1000.0, alarms ? "WARNING" : "NORMAL", alarm_text);
        if (alarms != previous_alarms)
            printf("Alarm state changed: %s\n", alarms ? "ACTIVE" : "CLEARED");
        previous_alarms = alarms;
        print_statistics("Voltage", "V", &voltage);
        print_statistics("Current", "A", &current);
        print_statistics("Power", "W", &power_stats);
        fflush(stdout);
        previous_time = now;
        previous_power = power;
        if (config->sample_limit && voltage.count >= config->sample_limit) break;
        deadline += config->interval_seconds;
        /* Skip missed slots instead of producing a burst of catch-up samples. */
        if (monotonic_seconds(&now) != 0) {
            perror("Read monotonic clock"); status = 1; break;
        }
        if (deadline < now)
            deadline += (floor((now - deadline) / config->interval_seconds) + 1) * config->interval_seconds;
        if (wait_until(deadline, &watch_input) != 0) {
            perror("Wait for sample"); status = 1; break;
        }
    }
finish:
    if (fclose(csv) != 0) { perror("Close CSV"); status = 1; }
    sigaction(SIGINT, &old_int, NULL);
    sigaction(SIGTERM, &old_term, NULL);
    printf("\nMonitoring stopped. Samples: %zu; energy: %.9f Wh\n", voltage.count, energy_wh);
    return status;
}
