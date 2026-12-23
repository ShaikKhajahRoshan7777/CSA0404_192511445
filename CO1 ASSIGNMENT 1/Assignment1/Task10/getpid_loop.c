#define _GNU_SOURCE
#include <unistd.h>
#include <sys/syscall.h>
int main(void)
{
    for (int i = 0; i < 1000000; i++) syscall(SYS_getpid);
    return 0;
}
