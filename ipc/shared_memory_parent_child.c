#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
    int shmid;
    char *shared_memory;
    pid_t pid;

    shmid = shmget((key_t)2100, 1024, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shared_memory = (char *)shmat(shmid, NULL, 0);
    if (shared_memory == (char *)-1) {
        perror("shmat");
        return 1;
    }

    strcpy(shared_memory, "Message from parent process using shared memory");

    pid = fork();
    if (pid < 0) {
        perror("fork");
        shmdt(shared_memory);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    if (pid == 0) {
        char *child_memory;

        child_memory = (char *)shmat(shmid, NULL, 0);
        if (child_memory == (char *)-1) {
            perror("shmat");
            return 1;
        }

        printf("Child read: %s\n", child_memory);

        if (shmdt(child_memory) == -1) {
            perror("shmdt");
            return 1;
        }

        return 0;
    }

    wait(NULL);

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
