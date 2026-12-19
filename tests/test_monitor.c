#include "monitor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    ReadingStats stats = {0};
    update_statistics(&stats, 30);
    assert(stats.count == 1 && stats.minimum == 30 && stats.maximum == 30);
    update_statistics(&stats, 10);
    update_statistics(&stats, 20);
    assert(stats.count == 3 && stats.minimum == 10 && stats.maximum == 30);
    assert(fabs(stats.average - 20) < 1e-12);
    update_statistics(&stats, NAN);
    assert(stats.count == 3);
    puts("Statistics tests passed");
    return 0;
}
