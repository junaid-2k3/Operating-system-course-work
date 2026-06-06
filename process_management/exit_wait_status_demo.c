#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    int status;
    pid_t pid;

    /* Fork Child 1 – exits with 0 */
    if (fork() == 0) exit(0);

    /* Fork Child 2 – now calls abort() instead of exit(42) */
    if (fork() == 0) abort();

    /* Parent: collect BOTH children */
    for (int i = 0; i < 2; i++) {
        pid = wait(&status);
        
        if (WIFEXITED(status)) {
            // This runs for Child 1
            printf("Child PID %d exited normally with code %d\n", 
                    pid, WEXITSTATUS(status));
        } 
        else if (WIFSIGNALED(status)) {
            // This runs for Child 2 (aborted)
            printf("Child PID %d was terminated by signal %d\n", 
                    pid, WTERMSIG(status));
        }
    }
    return 0;
}