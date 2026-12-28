#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#ifndef READ_BUFFER_SIZE
#define READ_BUFFER_SIZE 64
#endif

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return 2;
    }
    char buffer[READ_BUFFER_SIZE];
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) { perror("open"); return 1; }
    long calls = 0, bytes = 0;
    for (;;) {
        ++calls;
        ssize_t n = read(fd, buffer, sizeof buffer);
        if (n == 0) break;
        if (n < 0) { perror("read"); close(fd); return 1; }
        bytes += (long)n;
    }
    close(fd);
    printf("bytes %ld, read() calls %ld, buffer %d\n", bytes, calls, READ_BUFFER_SIZE);
    return 0;
}
