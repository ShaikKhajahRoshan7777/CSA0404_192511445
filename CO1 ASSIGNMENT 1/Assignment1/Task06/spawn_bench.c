#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <spawn.h>
#include <pthread.h>
#include <time.h>
#include <sys/wait.h>
extern char **environ;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void *job(void *a){return a;}
int main(void)
{
    char *args[] = {"true", NULL};
    double t = now();
    for (int i = 0; i < 1000; i++) {
        pid_t p = fork();
        if (p == 0) { execv("/bin/true", args); _exit(127); }
        waitpid(p, NULL, 0);
    }
    printf("fork+exec   : %.3f s for 1000\n", now() - t);
    t = now();
    for (int i = 0; i < 1000; i++) {
        pid_t p;
        if (posix_spawn(&p, "/bin/true", NULL, NULL, args, environ)) return 1;
        waitpid(p, NULL, 0);
    }
    printf("posix_spawn : %.3f s for 1000\n", now() - t);
    t = now();
    for (int i = 0; i < 1000; i++) {
        pthread_t th;
        if (pthread_create(&th, NULL, job, NULL)) return 1;
        pthread_join(th, NULL);
    }
    printf("threads     : %.3f s for 1000 (no new program)\n", now() - t);
    return 0;
}
