#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  
#include <sys/wait.h> 

int main()
{

    pid_t pid1 = fork();

    if (pid1 < 0)
    {
        perror("failed fork --");
        exit(1);
    }
    if (pid1 == 0)  // first child 
    {
        pid_t pid2 = fork();

        if (pid2 < 0)
        {
            perror("Fork 2 failed");
            exit(1);
        }
        if (pid2 == 0) // second child 
        {

            pid_t pid3 = fork();

            if (pid3 < 0)
            {
                perror("Fork 3 failed");
                exit(1);
            }

            if (pid3 == 0) // third child 
            {
                printf("Third child PID=%d — Terminating FIRST\n", getpid());

                exit(0);
            }

            wait(NULL);  // second child waiting for exit status of third child 

            printf("Second child (PID=%d) — Terminating SECOND (after 3rd, before 1st)\n", getpid());
            exit(0);
        }
        wait(NULL); // first child waiting for second child to end 
        printf("First child  (PID=%d) — Terminating THIRD (before parent)\n", getpid());
        exit(0);  // first child ends here 
    }

    wait(NULL);   // parent waits for its first child 
    printf("Parent       (PID=%d) — Terminating LAST\n", getpid());

    return 0;   
}