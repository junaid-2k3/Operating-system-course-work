#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork(); // system call to create a child process. 

    if (pid < 0) {
        printf("Unsuccessful Child Process Creation\n");
        exit(1); // Exit
    } else if (pid > 0) {
        wait(NULL); 
        printf("Even numbers from 1-10: ");
        for (int i = 2; i <= 10; i += 2)
            printf("%d ", i);
        printf("\nParent Ends\n");
    } else {
        printf("Parent ID: %d\n", getppid());
        printf("Odd numbers from 1-10: ");
        for (int i = 1; i <= 10; i += 2)
            printf("%d ", i);
        printf("\nChild Ends\n");
        // exit(0); 
    }

    return 0;
}