#include "power.h"
#include <math.h>

double calculate_power(double voltage, double current)
{
    if (!isfinite(voltage) || !isfinite(current) || voltage < 0 || current < 0)
        return NAN;
    return voltage * current;
}

double calculate_energy(double power_watts, double elapsed_seconds)
{
    if (!isfinite(power_watts) || !isfinite(elapsed_seconds) ||
        power_watts < 0 || elapsed_seconds < 0)
        return NAN;
    return power_watts * (elapsed_seconds / 3600.0);
}
