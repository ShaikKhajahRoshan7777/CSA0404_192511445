/* A second process cannot change (or see later changes to) card data. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void)
{
    char card[32] = "CARD-DEMO-1111";
    pid_t p = fork();
    if (p == 0) {
        strcpy(card, "OVERWRITTEN");
        printf("other program sees : %s (address %p)\n", card, (void *)card);
        return 0;
    }
    waitpid(p, NULL, 0);
    printf("payment program has: %s (address %p)\n", card, (void *)card);
    return 0;
}
