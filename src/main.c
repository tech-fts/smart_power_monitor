#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "sensor.h"

int main(){
    srand(time(NULL));
    printf("===========smart_power_monitor============\n");
    int i = 0;
    while(i< 10){
        SensorReading sensor = simulate_sensor_reading();

        printf("Sensor reading %d\n", i+1);
        printf("Sensor reading voltage : %.2f", sensor.voltage);
        printf("Sensor reading current : %.2f", sensor.current);
        printf("Sensot time stamp is : %ld", sensor.timestamp);
        sleep(1);
        i++;
    }

    printf("sensor reading end");
    return 0;
}