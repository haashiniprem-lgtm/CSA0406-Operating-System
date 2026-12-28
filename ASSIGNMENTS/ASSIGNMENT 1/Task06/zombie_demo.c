#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

/* Demonstration only: the parent deliberately does not wait during the 30s pause. */
int main(void)
{
    pid_t child = fork();
    if (child < 0) { perror("fork"); return 1; }
    if (child == 0) _exit(0);
    printf("parent PID %ld, child PID %ld; inspect with ps now\n",
           (long)getpid(), (long)child);
    fflush(stdout);
    sleep(30);
    return 0;
}
