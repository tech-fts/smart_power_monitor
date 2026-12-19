#include "sensor.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

double generate_rand_number(double max, double min){
    return (double)rand()/ RAND_MAX * (max - min) + min;
}

char *get_TimeStamp(time_t current_time){
    struct tm *local_time = localtime(&current_time);
    static char time_stamp[90];

    strftime(time_stamp, sizeof(time_stamp), "%Y-%m-%d %H:%M:%S", local_time);

    return time_stamp;
}

SensorReading simulate_sensor_reading(void){
    SensorReading sensor;
    sensor.voltage = generate_rand_number(13,12);
    sensor.current = generate_rand_number(1,3);
    time_t current_time = time(NULL);
    sensor.timestamp = current_time;

    return sensor;
}