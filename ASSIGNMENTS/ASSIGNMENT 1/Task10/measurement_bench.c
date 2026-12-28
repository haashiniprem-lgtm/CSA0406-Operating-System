#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <time.h>

#define LOOPS 1000000L
#define CHILDREN 1000
static volatile unsigned long sink;

__attribute__((noinline)) static void ordinary_function(void)
{
    sink += 1UL;
}

static double elapsed_seconds(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) + (double)(b.tv_nsec - a.tv_nsec) / 1e9;
}

int main(int argc, char **argv)
{
    if (argc != 2 || (strcmp(argv[1], "getpid") != 0 &&
                      strcmp(argv[1], "ordinary") != 0 &&
                      strcmp(argv[1], "fork") != 0)) {
        fprintf(stderr, "usage: %s getpid|ordinary|fork\n", argv[0]);
        return 2;
    }
    struct timespec start, finish;
    if (strcmp(argv[1], "getpid") == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (long i = 0; i < LOOPS; ++i) sink += (unsigned long)getpid();
        clock_gettime(CLOCK_MONOTONIC, &finish);
        printf("getpid loop: %.6f s for %ld calls\n", elapsed_seconds(start, finish), LOOPS);
    } else if (strcmp(argv[1], "ordinary") == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (long i = 0; i < LOOPS; ++i) ordinary_function();
        clock_gettime(CLOCK_MONOTONIC, &finish);
        printf("ordinary function loop: %.6f s for %ld calls\n", elapsed_seconds(start, finish), LOOPS);
    } else {
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (int i = 0; i < CHILDREN; ++i) {
            pid_t pid = fork();
            if (pid < 0) { perror("fork"); return 1; }
            if (pid == 0) _exit(0);
            if (waitpid(pid, NULL, 0) < 0) { perror("waitpid"); return 1; }
        }
        clock_gettime(CLOCK_MONOTONIC, &finish);
        printf("fork+wait loop: %.6f s for %d children\n", elapsed_seconds(start, finish), CHILDREN);
    }
    printf("checksum %lu\n", sink);
    return 0;
}
