#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>

#include "sensor.h"
#include "power.h"
#include "alarm.h"
#include "monitor.h"

#define power_threshould 30.0

void start_monitoring(void){
    char input;
    bool running = true;

    printf("\n=== SMART POWER MONITOR ===\n");
    printf("Press q + Enter to stop monitoring.\n\n");

    while (running){
    SensorReading reading = simulate_sensor_reading();

    double power = calculate_power(reading.voltage, reading.current);

    bool alarm = check_power(power, power_threshould);

    printf("Voltage: %.2f V\n", reading.voltage);
    printf("Current: %.2f A\n", reading.current);
    printf("Power: %.2f W\n", power);

    if(alarm){
        printf("Status: Warning! High power consumption!\n");
    }else{
        printf("Status: NORMAL \n");
    }

    printf("==============================\n");
    fflush(stdout);

    fd_set input_set;
    FD_ZERO(&input_set);
    FD_SET(STDIN_FILENO, &input_set);

    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    int result = select(
        STDIN_FILENO + 1,
        &input_set,
        NULL,
        NULL,
        &timeout
    );

    if(result > 0){
        input = getchar();

        if(input == 'q' || input == 'Q'){
            running = false;
        }
    }
    }

    printf("\nMonitoring stopped.\n");
}
