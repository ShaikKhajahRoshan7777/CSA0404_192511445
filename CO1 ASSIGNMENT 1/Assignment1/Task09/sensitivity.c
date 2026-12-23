#include <stdio.h>
/* Average access time (ns) of a three-level hierarchy: a cache hit costs t1;
   a cache miss goes to main memory, which hits with probability h2 and costs
   t2; a memory miss goes to the SSD and costs t3. */
double avg_access(double h1, double t1, double h2, double t2, double t3)
{
    // TODO 1: completed
    return h1 * t1 + (1 - h1) * (h2 * t2 + (1 - h2) * t3);
}
int main(void)
{
    double base = avg_access(0.90, 1, 0.990, 100, 100000);
    double c = avg_access(0.91, 1, 0.990, 100, 100000);
    double m = avg_access(0.90, 1, 0.991, 100, 100000);
    printf("case A base         : %.3f ns\n", base);
    printf("cache hit  +1%%      : %.3f ns (saves %.3f)\n", c, base - c);
    printf("memory hit +0.1%%    : %.3f ns (saves %.3f)\n", m, base - m);
    printf("SSD share in case A : %.1f%%\n", 100 * (0.10 * 0.01 * 100000) / base);
    return 0;
}
