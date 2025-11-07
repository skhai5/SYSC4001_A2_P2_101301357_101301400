// part4.c — Part II-4: shared memory (System V)
// Build: gcc part4.c -o part4
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

typedef struct {
    int multiple;      // e.g., 3
    long counter;      // shared counter from Process 1
} Shared;

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

    // 1) Create shared memory segment
    int shmid = shmget(0x12345, sizeof(Shared), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); return 1; }

    Shared *sh = (Shared*)shmat(shmid, NULL, 0);
    if (sh == (void*)-1) { perror("shmat"); return 1; }

    // Initialize shared values (Process 1 does this before fork)
    sh->multiple = 3;    // can be changed later; both adapt
    sh->counter  = 0;    // Process 1’s shared counter

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        // -------- Process 2 --------
        // Wait until Process 1’s counter > 100
        while (sh->counter <= 100) {
            usleep(10000);
        }

        // React to shared vars; run until counter > 500 (then both end)
        while (sh->counter <= 500) {
            long c = sh->counter;  // read snapshot
            if (c % sh->multiple == 0) {
                printf("[P2 pid=%d] counter=%ld is a multiple of %d\n",
                       getpid(), c, sh->multiple);
            } else {
                printf("[P2 pid=%d] counter=%ld\n", getpid(), c);
            }
            usleep(80000);
        }

        // Detach and exit
        shmdt(sh);
        exit(0);
    } else {
        // -------- Process 1 --------
        while (sh->counter <= 500) {
            // increment shared counter
            long c = ++(sh->counter);
            if (c % sh->multiple == 0) {
                printf("[P1 pid=%d] counter=%ld is a multiple of %d\n",
                       getpid(), c, sh->multiple);
            } else {
                printf("[P1 pid=%d] counter=%ld\n", getpid(), c);
            }
            usleep(60000);
        }

        // Wait for P2 to finish, then clean up
        wait(NULL);
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL); // remove segment
        printf("[P1 pid=%d] done; shared memory cleaned up.\n", getpid());
    }
}
