// proc2.c — launched by exec(); decrements and prints multiples of 3

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    long counter = 0;

    while (1) {
        if (counter % 3 == 0)
            printf("[proc2 pid=%d] Cycle %ld — %ld is a multiple of 3\n",
                   getpid(), counter, counter);
        else
            printf("[proc2 pid=%d] Cycle %ld\n", getpid(), counter);
        counter--;
        usleep(400000); // slower for clarity
    }
}
