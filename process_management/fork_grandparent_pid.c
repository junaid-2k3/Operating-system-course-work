#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // We get the Grandparent PID before forking so the child inherits this value
    pid_t grandparent_pid = getppid();

    pid_t pid = fork();

    if (pid < 0) { 
        perror("fork"); 
        return 1; 
    }

    if (pid == 0) {
        /* child branch */
        printf("[CHILD] My PID: %d\n", getpid());
        printf("[CHILD] My Parent PID: %d\n", getppid());
        printf("[CHILD] My Grandparent PID: %d\n", grandparent_pid);
    } else {
        /* parent branch */
        printf("[PARENT] My PID: %d\n", getpid());
        printf("[PARENT] My Parent (Grandparent) PID: %d\n", getppid());
        
        wait(NULL); // Wait for the child to finish
    }

    return 0;
}