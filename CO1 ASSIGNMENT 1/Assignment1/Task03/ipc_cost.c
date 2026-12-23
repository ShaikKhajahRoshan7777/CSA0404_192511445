/* One system call versus a request/reply between two processes. */
#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/wait.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e9+t.tv_nsec;}
int main(void)
{
    const int N = 100000; int rq[2], rp[2]; char c = 'x';
    if (pipe(rq) || pipe(rp)) return 1;
    double t = now();
    for (int i = 0; i < N; i++) syscall(SYS_getpid);
    printf("direct system call     : %.0f ns\n", (now() - t) / N);
    pid_t p = fork();
    if (p == 0) {
        close(rq[1]);
        while (read(rq[0], &c, 1) == 1) if (write(rp[1], &c, 1) != 1) break;
        _exit(0);
    }
    t = now();
    for (int i = 0; i < N; i++)
        if (write(rq[1], &c, 1) != 1 || read(rp[0], &c, 1) != 1) return 1;
    printf("message round trip     : %.0f ns\n", (now() - t) / N);
    close(rq[1]); waitpid(p, NULL, 0);
    return 0;
}
