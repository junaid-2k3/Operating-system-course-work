#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>

int main() {
    int shmid;
    char *shared_memory;
    int num;
    int i;
    char out[100];

    shmid = shmget((key_t)3100, 1024, 0666);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shared_memory = (char *)shmat(shmid, NULL, 0);
    if (shared_memory == (char *)-1) {
        perror("shmat");
        return 1;
    }

    while (shared_memory[0] == '\0') {
        usleep(10000);
    }

    num = atoi(shared_memory);
    strcpy(shared_memory, "ready");

    for (i = 1; i <= 10; i++) {
        while (strcmp(shared_memory, "*") != 0) {
            usleep(10000);
        }

        snprintf(out, sizeof(out), "%d", i * num);
        strcpy(shared_memory, out);
    }

    if (shmdt(shared_memory) == -1) {
        perror("shmdt");
        return 1;
    }

    return 0;
}
