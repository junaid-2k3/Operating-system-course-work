#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

// fork() returns:
// 0  -> child process
// >0 -> parent process (PID of child)
// <0 -> fork failed

int main() {

    int x = 10;
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        // printf("Child process having PID %d, x = %d\n", getpid(), x);
        printf("Child process having PID %d and the value of x is %d\n", getpid(), x);
        x = x + 5;
        printf("Child modified x = %d\n", x);
    }
    else {
        // Parent process
        wait(NULL); // wait for child to finish
        printf("Parent process having PID %d, child PID %d\n", getpid(), pid);
        printf("Parent x = %d\n", x);
    }

    return 0;
}