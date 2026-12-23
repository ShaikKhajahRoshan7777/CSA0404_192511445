/* usage: ./count_bench <file> <buffer-size> */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    size_t b = strtoul(argv[2], NULL, 10);
    char *buf = malloc(b);
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0 || !buf) return 1;
    long calls = 0, bytes = 0;
    ssize_t n;
    do { n = read(fd, buf, b); calls++; if (n > 0) bytes += n; } while (n > 0);
    printf("bytes %ld, buffer %zu, read() calls %ld\n", bytes, b, calls);
    close(fd); free(buf);
    return 0;
}
