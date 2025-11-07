// proc1.c — parent process (prints multiples of 3 and launches proc2 via exec)

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0); // unbuffered output

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child: replace itself with proc2 executable
        execl("./proc2", "proc2", NULL);
        perror("exec failed");
        exit(1);
    } else {
        // Parent: print multiples of 3
        long counter = 0;
        while (1) {
            if (counter % 3 == 0)
                printf("[proc1 pid=%d] Cycle %ld — %ld is a multiple of 3\n",
                       getpid(), counter, counter);
            else
                printf("[proc1 pid=%d] Cycle %ld\n", getpid(), counter);
            counter++;
            usleep(300000); // slow output
        }
    }
}
