#include "alarm.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    AlarmThresholds t = {11.5, 13.5, 3.0, 50.0};
    assert(alarm_thresholds_valid(&t));
    assert(evaluate_alarms(12.5, 2, &t) == ALARM_NONE);
    assert(evaluate_alarms(11.5, 3, &t) == ALARM_NONE);
    assert(evaluate_alarms(13.5, 3, &t) == ALARM_NONE);
    assert(evaluate_alarms(11.49, 2, &t) == ALARM_UNDERVOLTAGE);
    assert(evaluate_alarms(13.51, 2, &t) == ALARM_OVERVOLTAGE);
    assert(evaluate_alarms(12, 3.01, &t) == ALARM_OVERCURRENT);
    assert(evaluate_alarms(15, 5, &t) ==
           (ALARM_OVERVOLTAGE | ALARM_OVERCURRENT | ALARM_HIGH_POWER));
    /* A healthy reading immediately clears all active alarms. */
    assert(evaluate_alarms(12.5, 2, &t) == ALARM_NONE);
    assert(evaluate_alarms(NAN, 2, &t) == ALARM_INVALID_READING);
    assert(evaluate_alarms(12, -1, &t) == ALARM_INVALID_READING);
    assert(evaluate_alarms(12, 2, NULL) == ALARM_INVALID_READING);
    t.max_voltage = t.min_voltage;
    assert(!alarm_thresholds_valid(&t));
    assert(!check_power(30, 30));
    assert(check_power(30.01, 30));
    char text[128];
    format_alarms(ALARM_OVERVOLTAGE | ALARM_OVERCURRENT, text, sizeof(text));
    assert(!strcmp(text, "OVERVOLTAGE|OVERCURRENT"));
    char small[2];
    format_alarms(ALARM_OVERVOLTAGE, small, sizeof(small));
    assert(small[1] == '\0');
    puts("Alarm tests passed");
    return 0;
}
