// part3.c — Part II-3: using wait() for synchronization
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process — will decrement until below −500, then exit
        long counter = 0;
        while (counter > -500) {
            printf("[child pid=%d] counter=%ld\n", getpid(), counter);
            counter--;
            usleep(200000); // 0.2 s delay
        }
        printf("[child pid=%d] finished, counter =%ld\n", getpid(), counter);
        exit(0); // signals completion
    } else {
        // Parent waits for child to finish
        printf("[parent pid=%d] waiting for child (pid=%d)…\n", getpid(), pid);
        wait(NULL); // block until child exits
        printf("[parent pid=%d] child finished — parent ending too.\n", getpid());
    }
}
