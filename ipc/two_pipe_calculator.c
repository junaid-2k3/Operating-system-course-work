#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

typedef struct {
    int a;
    int b;
    char op;
} calc_input;

double compute(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') {
        if (b == 0) return 0;
        return (double)a / (double)b;
    }
    return 0;
}

int main(void) {
    int p2c[2], c2p[2];
    calc_input in;
    double result = 0;

    pipe(p2c);
    pipe(c2p);

    int pid = fork();

    if (pid > 0) {
        close(p2c[0]);
        close(c2p[1]);

        printf("Enter first integer: ");
        scanf("%d", &in.a);
        printf("Enter operator (+,-,*,/): ");
        scanf(" %c", &in.op);
        printf("Enter second integer: ");
        scanf("%d", &in.b);

        write(p2c[1], &in, sizeof(in));
        close(p2c[1]);

        read(c2p[0], &result, sizeof(result));
        close(c2p[0]);

        wait(NULL);

        if (in.op == '/') {
            printf("Result: %d %c %d = %.2f\n", in.a, in.op, in.b, result);
        } else {
            printf("Result: %d %c %d = %.0f\n", in.a, in.op, in.b, result);
        }
    } else if (pid == 0) {
        close(p2c[1]);
        close(c2p[0]);

        read(p2c[0], &in, sizeof(in));
        close(p2c[0]);

        result = compute(in.a, in.b, in.op);

        write(c2p[1], &result, sizeof(result));
        close(c2p[1]);
        exit(0);
    } else {
        printf("fork failed\n");
    }

    return 0;
}
