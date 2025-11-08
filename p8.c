// Salma Khai 101301357
// Caroline Twelves 101301400




// p8.c
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/sem.h>

struct SharedBlock {
    int factor;
    int index;
};

union SemCtrl {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
#if defined(__linux__)
    struct seminfo *__buf;
#endif
};

int acquire_lock(int sid) {
    struct sembuf op = {0, -1, 0};
    return semop(sid, &op, 1);
}

int release_lock(int sid) {
    struct sembuf op = {0, 1, 0};
    return semop(sid, &op, 1);
}

int main() {
    const int MEM_SIZE = 4096;
    const char *mem_label = "OS_DATA";
    int shm_fd = shm_open(mem_label, O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        return 1;
    }

    struct SharedBlock *block = mmap(0, MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (block == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    key_t key = ftok("/tmp", 'K');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int semid = semget(key, 1, 0666);
    if (semid == -1) {
        perror("semget");
        return 1;
    }

    int last_seen = -1;
    while (block->index <= 99) {
        acquire_lock(semid);
        if (block->index != last_seen) {
            printf("P2 | index=%d (waiting >100)\n", block->index);
            last_seen = block->index;
        }
        release_lock(semid);
        usleep(70000);
    }

    while (block->index <= 500) {
        acquire_lock(semid);
        int val = block->index;
        int mul = block->factor;
        release_lock(semid);

        if (val > 500) break;

        if (val % mul == 0)
            printf("P2 | index=%d - %d is a multiple of %d\n", val, val, mul);
        else
            printf("P2 | index=%d\n", val);

        usleep(90000);
    }

    printf("P2 | exiting (index > 500)\n");
    munmap(block, MEM_SIZE);
    return 0;
}



