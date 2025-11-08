// Salma Khai 101301357
// Caroline Twelves 101301400



#include <stdio.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <stdlib.h>

struct shmdata { int multiple; int counter; };

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0);

    key_t key = ftok("/tmp", 'M');                 // must match p4_p1
    int shmid = shmget(key, sizeof(struct shmdata), 0666);
    if (shmid < 0) { perror("shmget (p2)"); return 1; }

    struct shmdata *p = shmat(shmid, NULL, 0);
    if (p == (void*)-1) { perror("shmat (p2)"); return 1; }

    while (p->counter <= 100) {                    // wait phase
        // print once per new value (optional)
        static int last = -1;
        if (p->counter != last) {
            printf("Process 2: counter=%d (waiting >100)\n", p->counter);
            last = p->counter;
        }
        usleep(20000);
    }

    while (p->counter <= 500) {                    // react to shared counter
        if (p->counter % p->multiple == 0)
            printf("Process 2: counter=%d — multiple of %d\n", p->counter, p->multiple);
        else
            printf("Process 2: counter=%d\n", p->counter);
        usleep(30000);
    }

    printf("Process 2: counter exceeded 500; exiting.\n");
    shmdt(p);
    return 0;
}
