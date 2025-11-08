// Salma Khai 101301357
// Caroline Twelves 101301400

#include <stdio.h>
#include <unistd.h>  
#include <sys/types.h>
#include <stdlib.h>
#include <sys/wait.h>


int main()
{  
    pid_t pid;
    pid_t pid1;
   
    pid = fork();
    int status;

    if (pid < 0) {
        fprintf(stderr, "Fork Failed");
        return 1;
    }

    else if (pid == 0) {
        execl("./p4", "p4", NULL);
        perror("execl failed");
        exit(1);
    }    

    else {
        int counter = 0;
        pid1 = getpid();

        while(1){
            if (waitpid(pid, &status, WNOHANG) != 0) {
                printf("Process 1 Exiting: Process 2 has finished.\n");
                break;
            }
            else if (counter % 3 == 0){
                printf("Process 1 Cycle number: %d - %d is a multiple of 3\n", counter, counter); /* C */
                sleep(1);
            }
            else{
                printf("Process 1 Cycle number: %d\n", counter);
                sleep(1);
            }
            counter++;
           
        }
    return 0;
    }
}
