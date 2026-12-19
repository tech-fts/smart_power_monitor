#include "monitor.h"
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void usage(const char *program)
{
    printf("Usage: %s [--samples N] [--interval SECONDS] [--csv PATH] [--fault]\n"
           "Defaults: continuous, 1 second, data/readings.csv, random DC readings.\n"
           "--samples 0 runs continuously. Interval range: 0.001 to 86400 seconds.\n", program);
}

int main(int argc, char **argv)
{
    MonitorConfig config = default_monitor_config();
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--help")) { usage(argv[0]); return 0; }
        if (!strcmp(argv[i], "--fault")) { config.fault_mode = true; continue; }
        const char *option = argv[i];
        if (++i >= argc) { fprintf(stderr, "Missing value for %s\n", option); return 1; }
        const char *value = argv[i];
        char *end;
        errno = 0;
        if (!strcmp(option, "--samples")) {
            if (*value < '0' || *value > '9') goto invalid;
            unsigned long long count = strtoull(value, &end, 10);
            if (errno || *end || count > SIZE_MAX) goto invalid;
            config.sample_limit = (size_t)count;
        } else if (!strcmp(option, "--interval")) {
            double seconds = strtod(value, &end);
            if (errno || end == value || *end || !isfinite(seconds) || seconds < 0.001 || seconds > 86400)
                goto invalid;
            config.interval_seconds = seconds;
        } else if (!strcmp(option, "--csv")) {
            if (!*value) goto invalid;
            config.csv_path = value;
        } else {
            fprintf(stderr, "Unknown option: %s\n", option); return 1;
        }
        continue;
invalid:
        fprintf(stderr, "Invalid value for %s: %s\n", option, value);
        return 1;
    }
    srand((unsigned)time(NULL));
    return start_monitoring(&config);
}
