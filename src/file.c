#include "file.h"
#include "alarm.h"
#include <errno.h>
#include <math.h>

FILE *open_readings_csv(const char *path)
{
    if (!path || !*path) { errno = EINVAL; return NULL; }
    FILE *stream = fopen(path, "a+");
    if (!stream) return NULL;
    if (fseek(stream, 0, SEEK_END) != 0) goto fail;
    long length = ftell(stream);
    if (length < 0) goto fail;
    if (length == 0 && fputs("timestamp,voltage_v,current_a,power_w,energy_wh,alarms\n", stream) == EOF)
        goto fail;
    if (fflush(stream) != 0) goto fail;
    return stream;
fail: {
    int saved = errno;
    fclose(stream);
    errno = saved;
    return NULL;
    }
}

int write_reading_csv(FILE *stream, const SensorReading *r,
                      double power_watts, double energy_wh, unsigned alarms)
{
    if (!stream || !r || !isfinite(r->voltage) || !isfinite(r->current) ||
        !isfinite(power_watts) || !isfinite(energy_wh) || r->voltage < 0 ||
        r->current < 0 || power_watts < 0 || energy_wh < 0) {
        errno = EINVAL;
        return -1;
    }
    char timestamp[32], alarm_text[128];
    struct tm *local = localtime(&r->timestamp);
    if (!local || !strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", local)) {
        errno = EINVAL;
        return -1;
    }
    format_alarms(alarms, alarm_text, sizeof(alarm_text));
    if (fprintf(stream, "%s,%.6f,%.6f,%.6f,%.9f,%s\n", timestamp,
                r->voltage, r->current, power_watts, energy_wh, alarm_text) < 0)
        return -1;
    return fflush(stream) == 0 ? 0 : -1;
}
