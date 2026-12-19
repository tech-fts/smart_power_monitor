#include "alarm.h"
#include "power.h"
#include <math.h>
#include <stdio.h>

bool check_power(double power, double power_threshold)
{
    return isfinite(power) && isfinite(power_threshold) && power > power_threshold;
}

bool alarm_thresholds_valid(const AlarmThresholds *t)
{
    return t && isfinite(t->min_voltage) && isfinite(t->max_voltage) &&
        isfinite(t->max_current) && isfinite(t->max_power) &&
        t->min_voltage >= 0 && t->max_voltage > t->min_voltage &&
        t->max_current > 0 && t->max_power > 0;
}

unsigned evaluate_alarms(double voltage, double current, const AlarmThresholds *t)
{
    double power = calculate_power(voltage, current);
    if (!alarm_thresholds_valid(t) || !isfinite(power))
        return ALARM_INVALID_READING;
    unsigned flags = ALARM_NONE;
    if (voltage < t->min_voltage) flags |= ALARM_UNDERVOLTAGE;
    if (voltage > t->max_voltage) flags |= ALARM_OVERVOLTAGE;
    if (current > t->max_current) flags |= ALARM_OVERCURRENT;
    if (check_power(power, t->max_power)) flags |= ALARM_HIGH_POWER;
    return flags;
}

void format_alarms(unsigned flags, char *buffer, size_t size)
{
    const unsigned bits[] = {ALARM_UNDERVOLTAGE, ALARM_OVERVOLTAGE,
        ALARM_OVERCURRENT, ALARM_HIGH_POWER, ALARM_INVALID_READING};
    const char *names[] = {"UNDERVOLTAGE", "OVERVOLTAGE", "OVERCURRENT",
        "HIGH_POWER", "INVALID_READING"};
    if (!buffer || !size) return;
    buffer[0] = '\0';
    size_t used = 0;
    if (flags == ALARM_NONE) {
        snprintf(buffer, size, "NONE");
        return;
    }
    for (size_t i = 0; i < sizeof(bits) / sizeof(bits[0]); ++i) {
        if (!(flags & bits[i])) continue;
        int written = snprintf(buffer + used, size - used, "%s%s",
                               used ? "|" : "", names[i]);
        if (written < 0 || (size_t)written >= size - used) return;
        used += (size_t)written;
    }
}
