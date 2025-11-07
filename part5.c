// part5.c — Part II-5: shared memory protected with semaphores
// Build: gcc part5.c -o part5
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

typedef struct {
    int multiple;
    long counter;
} Shared;

// semaphore helpers
void sem_wait_op(int semid) {
    struct sembuf op = {0, -1, 0}; // P (wait)
    semop(semid, &op, 1);
}
void sem_signal_op(int semid) {
    struct sembuf op = {0, 1, 0}; // V (signal)
    semop(semid, &op, 1);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

    // 1) Create shared memory
    int shmid = shmget(0x12345, sizeof(Shared), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); return 1; }

    Shared *sh = (Shared*)shmat(shmid, NULL, 0);
    if (sh == (void*)-1) { perror("shmat"); return 1; }

    sh->multiple = 3;
    sh->counter = 0;

    // 2) Create semaphore (1 = free)
    int semid = semget(0x54321, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget"); return 1; }
    semctl(semid, 0, SETVAL, 1);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        // ---------- Process 2 ----------
        while (sh->counter <= 100) usleep(10000);

        while (1) {
            sem_wait_op(semid); // lock
            if (sh->counter > 500) {
                sem_signal_op(semid);
                break;
            }
            long c = sh->counter;
            if (c % sh->multiple == 0)
                printf("[P2 pid=%d] counter=%ld is a multiple of %d\n",
                       getpid(), c, sh->multiple);
            else
                printf("[P2 pid=%d] counter=%ld\n", getpid(), c);
            sem_signal_op(semid); // unlock
            usleep(90000);
        }
        shmdt(sh);
        exit(0);
    } else {
        // ---------- Process 1 ----------
        while (1) {
            sem_wait_op(semid); // lock
            if (sh->counter > 500) {
                sem_signal_op(semid);
                break;
            }
            long c = ++(sh->counter);
            if (c % sh->multiple == 0)
                printf("[P1 pid=%d] counter=%ld is a multiple of %d\n",
                       getpid(), c, sh->multiple);
            else
                printf("[P1 pid=%d] counter=%ld\n", getpid(), c);
            sem_signal_op(semid); // unlock
            usleep(70000);
        }

        // Wait and cleanup
        wait(NULL);
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        printf("[P1 pid=%d] done; shared memory and semaphore removed.\n", getpid());
    }
}
