// Salma Khai 101301357
// Caroline Twelves 101301400

#include <stdio.h>
#include <unistd.h>

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0);

    long value = 0;
    long cycle = 0;

    // Infinite loop: decrement value, print cycle, highlight multiples of 3
    for (;;) {
        if (value % 3 == 0)
            printf("P2 | Cycle number: %ld – %ld is a multiple of 3\n", cycle, value);
        else
            printf("P2 | Cycle number: %ld\n", cycle);

        value--;
        cycle++;
        usleep(150000);    // 150 ms delay, different so outputs interleave
    }
}

