#ifndef MONITOR_H
#define MONITOR_H
#include <stdbool.h>
#include <stddef.h>
#include "alarm.h"

typedef struct {
    size_t count;
    double minimum;
    double maximum;
    double average;
} ReadingStats;

typedef struct {
    double interval_seconds;
    size_t sample_limit; /* Zero means continuous monitoring. */
    const char *csv_path;
    bool fault_mode;
    AlarmThresholds thresholds;
} MonitorConfig;

void update_statistics(ReadingStats *stats, double value);
MonitorConfig default_monitor_config(void);
int start_monitoring(const MonitorConfig *config);
#endif
