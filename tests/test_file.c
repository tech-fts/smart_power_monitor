#include "file.h"
#include "alarm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    char path[] = "/tmp/smart_power_csv_XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0);
    close(fd);
    SensorReading reading = {12.5, 2.0, 0};
    FILE *stream = open_readings_csv(path);
    assert(stream);
    assert(write_reading_csv(stream, &reading, 25, 0.5, ALARM_NONE) == 0);
    assert(fclose(stream) == 0);
    stream = open_readings_csv(path);
    assert(stream);
    assert(write_reading_csv(stream, &reading, 25, 0.75, ALARM_HIGH_POWER) == 0);
    assert(fclose(stream) == 0);
    stream = fopen(path, "r");
    assert(stream);
    char line[256];
    assert(fgets(line, sizeof(line), stream));
    assert(!strcmp(line, "timestamp,voltage_v,current_a,power_w,energy_wh,alarms\n"));
    assert(fgets(line, sizeof(line), stream));
    assert(strstr(line, ",12.500000,2.000000,25.000000,0.500000000,NONE"));
    assert(fgets(line, sizeof(line), stream));
    assert(strstr(line, ",0.750000000,HIGH_POWER"));
    assert(!fgets(line, sizeof(line), stream));
    fclose(stream);
    unlink(path);
    assert(open_readings_csv("") == NULL);
    assert(write_reading_csv(NULL, &reading, 25, 0, 0) == -1);
    puts("CSV tests passed");
    return 0;
}
