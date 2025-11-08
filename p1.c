//Salma Khai 101301357
// Caroline Twelves 101301400

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0);     // flush after each line

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        // Child replaces itself with Process 2 executable
        execl("./p2", "p2", (char *)NULL);
        perror("execl ./p2");
        _exit(127);
    }

    long value = 0;
    long cycle = 0;

    // Infinite loop: increment value, print cycle, highlight multiples of 3
    for (;;) {
        if (value % 3 == 0)
            printf("P1 | Cycle number: %ld – %ld is a multiple of 3\n", cycle, value);
        else
            printf("P1 | Cycle number: %ld\n", cycle);

        value++;
        cycle++;
        usleep(120000);    // 120 ms delay to slow display
    }
}

