#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "monitor.h"

int main(void)
{
    srand(time(NULL));

    start_monitoring();

    return 0;
}