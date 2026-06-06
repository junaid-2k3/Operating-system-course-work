#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int n;
    printf("Enter number of child processes to create: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            printf("Fork failed\n");
            exit(1);   // exit with status 1 on failure
        } else if (pid == 0) {
            printf("Child %d created: PID=%d, Parent PID=%d\n", i+1, getpid(), getppid());
            exit(0);  // Child exits so it doesn't fork again
            // if we didn't exit here, the child would continue the loop and create more children, which is not intended
        }
    }

    // Parent waits for all children // collects their exit status to prevent zombie processes
    for (int i = 0; i < n; i++)
        wait(NULL); 
    return 0;
} 