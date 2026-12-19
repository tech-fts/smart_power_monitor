#include "power.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    assert(fabs(calculate_power(12.5, 2.0) - 25.0) < 1e-12);
    assert(calculate_power(0, 3) == 0);
    assert(fabs(calculate_energy(25, 3600) - 25.0) < 1e-12);
    assert(fabs(calculate_energy(1000, 1) - 1.0 / 3.6) < 1e-12);
    assert(calculate_energy(25, 0) == 0);
    assert(isnan(calculate_power(-1, 2)));
    assert(isnan(calculate_power(NAN, 2)));
    assert(isnan(calculate_energy(25, -1)));
    assert(isnan(calculate_energy(INFINITY, 1)));
    puts("Power tests passed");
    return 0;
}
