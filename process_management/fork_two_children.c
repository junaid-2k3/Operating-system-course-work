#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
int main() {
pid_t c1 = fork();

if(c1 == 0) {
    printf("Child 1\n");
    return 0;
}

pid_t c2 = fork();

if(c2 == 0) {
    printf("Child 2\n");
    return 0;
}

wait(NULL);
wait(NULL);

printf("Parent\n");
}