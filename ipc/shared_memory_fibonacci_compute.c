#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>

int main() {
    int shmid_a;
    int shmid_b;
    int *a;
    int *b;
    int n;
    int i;
    int sum;

    shmid_a = shmget((key_t)4101, sizeof(int), 0666);
    if (shmid_a == -1) {
        perror("shmget");
        return 1;
    }

    shmid_b = shmget((key_t)4102, sizeof(int), 0666);
    if (shmid_b == -1) {
        perror("shmget");
        return 1;
    }

    a = (int *)shmat(shmid_a, NULL, 0);
    if (a == (int *)-1) {
        perror("shmat");
        return 1;
    }

    b = (int *)shmat(shmid_b, NULL, 0);
    if (b == (int *)-1) {
        perror("shmat");
        shmdt(a);
        return 1;
    }

    printf("Enter n (1-100): ");
    if (scanf("%d", &n) != 1) {
        shmdt(a);
        shmdt(b);
        return 1;
    }

    if (n < 1) {
        n = 1;
    }
    if (n > 100) {
        n = 100;
    }

    printf("Fibonacci: %d %d", *a, *b);

    for (i = 0; i < n; i++) {
        sum = *a + *b;
        *a = *b;
        *b = sum;
        printf(" %d", sum);
    }
    printf("\n");

    if (shmdt(a) == -1) {
        perror("shmdt");
        return 1;
    }

    if (shmdt(b) == -1) {
        perror("shmdt");
        return 1;
    }

    if (shmctl(shmid_a, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return 1;
    }

    if (shmctl(shmid_b, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return 1;
    }

    return 0;
}
