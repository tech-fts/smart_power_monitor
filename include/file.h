#ifndef FILE_H
#define FILE_H
#include <stdio.h>
#include "sensor.h"

/* Append readings; create a header for an empty file. Caller owns the stream. */
FILE *open_readings_csv(const char *path);
int write_reading_csv(FILE *stream, const SensorReading *reading,
                      double power_watts, double energy_wh, unsigned alarms);
#endif
