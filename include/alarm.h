#ifndef ALARM_H
#define ALARM_H
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    ALARM_NONE = 0,
    ALARM_UNDERVOLTAGE = 1u << 0,
    ALARM_OVERVOLTAGE = 1u << 1,
    ALARM_OVERCURRENT = 1u << 2,
    ALARM_HIGH_POWER = 1u << 3,
    ALARM_INVALID_READING = 1u << 4
} AlarmFlags;

typedef struct {
    double min_voltage;
    double max_voltage;
    double max_current;
    double max_power;
} AlarmThresholds;

bool check_power(double power, double power_threshold);
bool alarm_thresholds_valid(const AlarmThresholds *thresholds);
unsigned evaluate_alarms(double voltage, double current, const AlarmThresholds *thresholds);
/* Produce a comma-free list suitable for a CSV field. */
void format_alarms(unsigned flags, char *buffer, size_t size);
#endif
