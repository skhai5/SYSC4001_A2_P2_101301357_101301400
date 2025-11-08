// Salma Khai 101301357
// Caroline Twelves 101301400

#include <stdio.h>
#include <unistd.h>  
#include <sys/types.h>
#include <stdlib.h>

int main()
{  
    int counter = 0;
    while(counter >= -500){
        if (counter % 3 == 0){
            printf("Process 2 Cycle number: %d - (%d) is a multiple of 3\n", counter, counter);
            sleep(1);
        }
        else{
            printf("Process 2 Cycle number: %d\n", counter);
            sleep(1);
        }
        counter--;

    }
    printf("Process 2 Exiting: Reached a value smaller than -500\n");
    return 0;
}
