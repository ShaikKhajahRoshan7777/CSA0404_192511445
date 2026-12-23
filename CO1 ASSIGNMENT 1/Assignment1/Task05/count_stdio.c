#include <stdio.h>
#include <string.h>
int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "events.log", "r");
    if (!f) { perror("fopen"); return 1; }
    char line[64];
    long lines = 0, bytes = 0;
    while (fgets(line, sizeof line, f)) {
        size_t n = strlen(line);
        bytes += n;
        if (n && line[n - 1] == '\n') lines++;
    }
    fclose(f);
    printf("lines %ld, bytes %ld\n", lines, bytes);
    return 0;
}
