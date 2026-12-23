#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e9+t.tv_nsec;}
int main(void)
{
    const int N = 1000000; struct timespec ts;
    double t = now();
    for (int i = 0; i < N; i++) clock_gettime(CLOCK_MONOTONIC, &ts);
    printf("clock_gettime via vDSO   : %.1f ns/call\n", (now() - t) / N);
    t = now();
    for (int i = 0; i < N; i++) syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &ts);
    printf("clock_gettime via syscall: %.1f ns/call\n", (now() - t) / N);
    return 0;
}
