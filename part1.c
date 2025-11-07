// part1.c — Part II.1: two concurrent processes using fork()
// Build: gcc part1.c -o part1
// Run:   ./part1 &   (then find PIDs with ps; kill them with kill <PID>)

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0); // immediate printing

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    unsigned long counter = 0;
    if (pid == 0) {
        printf("[child pid=%d] starting...\n", getpid());
        while (1) {
            printf("[child pid=%d] counter=%lu\n", getpid(), counter++);
            usleep(200000); // delay 0.2s
        }
    } else {
        printf("[parent pid=%d] child pid=%d started...\n", getpid(), pid);
        while (1) {
            printf("[parent pid=%d] counter=%lu\n", getpid(), counter++);
            usleep(200000); // delay 0.2s
        }
    }
}
