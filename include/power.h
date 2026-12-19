#ifndef POWER_H
#define POWER_H

double calculate_power(double voltage, double current);
/* Returns Wh for a power held over elapsed_seconds; invalid input yields NAN. */
double calculate_energy(double power_watts, double elapsed_seconds);

#endif
