/* x86-64 Linux: a user program tries privileged instructions. */
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
static void attempt(const char *name, int which)
{
    fflush(stdout);
    pid_t p = fork();
    if (p == 0) {
        if (which == 0) __asm__ volatile("cli"); /* disable interrupts */
        else            __asm__ volatile("hlt"); /* halt processor     */
        _exit(0);
    }
    int st;
    waitpid(p, &st, 0);
    if (WIFSIGNALED(st)) printf("%s: blocked by CPU, signal %d\n", name, WTERMSIG(st));
    else                 printf("%s: executed\n", name);
}
int main(void) { attempt("cli", 0); attempt("hlt", 1); return 0; }
