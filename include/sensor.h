#ifndef SENSOR_H
#define SENSOR_H

#include <time.h>

typedef struct {
    double voltage;
    double current;
    time_t timestamp;
} SensorReading;

SensorReading simulate_sensor_reading(void);
#endif