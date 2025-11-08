// Salma Khai 101301357
// Caroline Twelves 101301400


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <sys/ipc.h>

struct shmdata { int multiple; int counter; };

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0);

    key_t key = ftok("/tmp", 'M');                 // same key in both procs
    int shmid = shmget(key, sizeof(struct shmdata), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); return 1; }

    struct shmdata *p = shmat(shmid, NULL, 0);
    if (p == (void*)-1) { perror("shmat"); return 1; }

    p->multiple = 3;     // can change at runtime
    p->counter  = 0;

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        execl("./p6", "p6", (char*)NULL);    // run Process 2
        perror("execl ./p6");
        _exit(127);
    }

    while (p->counter <= 500) {
        if (p->counter % p->multiple == 0)
            printf("Process 1: counter=%d — multiple of %d\n", p->counter, p->multiple);
        else
            printf("Process 1: counter=%d\n", p->counter);
        p->counter++;
        usleep(30000);
    }

    printf("Process 1: counter exceeded 500; exiting.\n");
    wait(NULL);

    shmdt(p);
    shmctl(shmid, IPC_RMID, NULL);                 // remove segment
    return 0;
}
