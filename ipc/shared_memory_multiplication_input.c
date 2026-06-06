#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>

int main() {
    int shmid;
    char *shared_memory;
    char number[100];
    int i;

    shmid = shmget((key_t)3100, 1024, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shared_memory = (char *)shmat(shmid, NULL, 0);
    if (shared_memory == (char *)-1) {
        perror("shmat");
        return 1;
    }

    printf("Enter a number: ");
    if (fgets(number, sizeof(number), stdin) == NULL) {
        shmdt(shared_memory);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    number[strcspn(number, "\n")] = '\0';

    strcpy(shared_memory, number);

    while (strcmp(shared_memory, "ready") != 0) {
        usleep(10000);
    }

    printf("%s\n", shared_memory);
    strcpy(shared_memory, "*");

    for (i = 1; i <= 10; i++) {
        while (strcmp(shared_memory, "*") == 0) {
            usleep(10000);
        }

        printf("%s\n", shared_memory);

        if (i < 10) {
            strcpy(shared_memory, "*");
        }
    }

    if (shmdt(shared_memory) == -1) {
        perror("shmdt");
        return 1;
    }

    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return 1;
    }

    return 0;
}
