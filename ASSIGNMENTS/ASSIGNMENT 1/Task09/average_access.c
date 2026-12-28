#include <stdio.h>

/* Weighted average access time for cache, memory, and SSD. */
double avg_access(double h1, double t1, double h2, double t2, double t3)
{
    return h1 * t1 + (1.0 - h1) * (h2 * t2 + (1.0 - h2) * t3);
}

int main(void)
{
    /* cache hit ratio, cache time, memory hit ratio, memory time, SSD time */
    double cfg[3][5] = {
        {0.90, 1, 0.990,  100, 100000},
        {0.98, 1, 0.999,  100, 100000},
        {0.99, 1, 0.9999, 100, 100000}
    };
    const char *name[3] = {"A", "B", "C"};
    for (int i = 0; i < 3; i++)
        printf("case %s: cache %.1f%%, memory %.2f%% -> %.3f ns\n", name[i],
               cfg[i][0] * 100, cfg[i][2] * 100,
               avg_access(cfg[i][0], cfg[i][1], cfg[i][2], cfg[i][3], cfg[i][4]));
    return 0;
}
