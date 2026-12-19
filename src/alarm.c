#include <stdio.h>
#include <stdbool.h>
#include "alarm.h"

bool check_power(double power, double power_threshould){
    if(power > power_threshould){
        return true;  
    }

    return false;
}