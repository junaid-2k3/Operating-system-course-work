// #include <stdio.h>
// #include <unistd.h>
// #include <sys/wait.h>

// int main(){
//     printf("root pid : %d", getpid());
//     // creating four children processes 
//    for(int i = 0; i < 4; i++) {
//     int pid = fork();

//     if(pid == 0){
//         printf("\nchild %d pid %d with parent %d", i+1, getpid(), getppid());
//         return 0;   // child stops here
//     }
// }
//     printf("\n parent is waiting for all children to finish"); 
//     wait(NULL); // wait for all child processes to finish
//     return 0;       
// }

// ----------------------------------------
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {

    printf("Parent Process\n");
    printf("PID  : %d\n", getpid());
    printf("PPID : %d\n\n", getppid());

    for (int i = 1; i <= 4; i++) {

        pid_t pid = fork();

        if (pid == 0) {   // child process

            printf("Child %d created\n", i);
            printf("PID  : %d\n", getpid());
            printf("PPID : %d\n\n", getppid());

            // Child 1 creates a grandchild
            if (i == 1) {

                pid_t gpid = fork();

                if (gpid == 0) {
                    printf("Grandchild of Child 1\n");
                    printf("PID  : %d\n", getpid());
                    printf("PPID : %d\n\n", getppid());
                    exit(0);
                }

                wait(NULL); // child1 waits for grandchild
            }

            exit(0); // child stops here (important)
        }
    }

    // parent waits for all 4 children
    for (int i = 0; i < 4; i++) {
        wait(NULL);
    }

    printf("Parent collected all children\n");

    return 0;
}