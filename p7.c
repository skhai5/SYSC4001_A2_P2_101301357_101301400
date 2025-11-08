// Salma Khai 101301357
// Caroline Twelves 101301400



// p7.c
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/sem.h>

struct SharedData {
    int factor;
    int index;
};

union SemData {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
#if defined(__linux__)
    struct seminfo *__buf;
#endif
};

int lock_sem(int semid) {
    struct sembuf sb = {0, -1, 0};
    return semop(semid, &sb, 1);
}

int unlock_sem(int semid) {
    struct sembuf sb = {0, 1, 0};
    return semop(semid, &sb, 1);
}

int main() {
    const int SIZE = 4096;
    const char *mem_name = "OS_DATA";

    int fd = shm_open(mem_name, O_CREAT | O_RDWR, 0666);
    ftruncate(fd, SIZE);
    struct SharedData *mem = mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    key_t key = ftok("/tmp", 'K');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        return 1;
    }

    union SemData semarg;
    semarg.val = 1;
    if (semctl(semid, 0, SETVAL, semarg) == -1) {
        perror("semctl");
        return 1;
    }

    if (lock_sem(semid) == -1) {
        perror("semop lock");
        return 1;
    }

    mem->factor = 3;
    mem->index = 0;

    if (unlock_sem(semid) == -1) {
        perror("semop unlock");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork failed\n");
        return 1;
    } else if (pid == 0) {
        execl("./p8", "p8", NULL);
        perror("execl failed");
        exit(1);
    } else {
        while (1) {
            if (lock_sem(semid) == -1) break;
            int temp = mem->index;
            if (temp > 500) {
                unlock_sem(semid);
                break;
            }
            if (temp % mem->factor == 0)
                printf("P1 | index=%d - %d is a multiple of %d\n", temp, temp, mem->factor);
            else
                printf("P1 | index=%d\n", temp);
            mem->index++;
            unlock_sem(semid);
            usleep(80000);
        }

        printf("P1 | exiting (index > 500)\n");
        wait(NULL);
        munmap(mem, SIZE);
        shm_unlink(mem_name);
        semctl(semid, 0, IPC_RMID);
    }

    return 0;
}



