#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
// #include <sys/types.h>

// Main process calls fork() four times in a loop
// 4 child processes are created and run in parallel
// Each child does some work and exits
// Parent calls wait() 4 times to wait for all children to finish

int main() {
    pid_t pid;
    int i;
    int num_children = 4;

    printf("Parent process started. PID = %d\n\n", getpid());

    for (i = 1; i <= num_children; i++) {
        pid = fork();

        if (pid < 0) {
            perror(" fork failed ");
            exit(1);

        } else if (pid == 0) { // its a child process 
            printf("Child %d created | PID = %d | Parent PID = %d\n",
                   i, getpid(), getppid());
            // Simulate some work
            sleep(i);
            printf("Child %d (PID = %d) has finished its work.\n", i, getpid());
            exit(0);  // Child exits
        }
    }
    printf("\nParent (PID = %d) is now waiting for all children...\n\n", getpid());

    for (i = 0; i < num_children; i++) {
        pid_t child_pid = wait(NULL);
        printf("Parent collected child with PID = %d\n", child_pid);
    }

    printf("\nAll children have terminated. Parent (PID = %d) exiting.\n", getpid());
    return 0;
}