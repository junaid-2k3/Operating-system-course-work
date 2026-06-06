#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>

int main() {
    int shmid;
    int *shared_value;

    shmid = shmget((key_t)4102, sizeof(int), 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shared_value = (int *)shmat(shmid, NULL, 0);
    if (shared_value == (int *)-1) {
        perror("shmat");
        return 1;
    }

    *shared_value = 1;

    if (shmdt(shared_value) == -1) {
        perror("shmdt");
        return 1;
    }

    return 0;
}
