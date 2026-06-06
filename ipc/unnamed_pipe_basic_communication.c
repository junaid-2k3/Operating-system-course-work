#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    int pipefd[2];
    char buffer[64] = {0};

    pipe(pipefd);
    int pid = fork();

    if (pid > 0)
    {
        printf("[Parent PID %d] Writing message...\n", getpid());
        write(pipefd[1], "Hello, Junaid!", 14);
        close(pipefd[1]);
        wait(NULL);
        // Removing close(pipefd[0]) here did not block this program because child does one fixed read; parent still leaks an FD and can cause EOF-related blocking in other patterns.
    }
    else if (pid == 0)
    {
        close(pipefd[1]);
        sleep(2);
        printf("[Child PID %d] Reading message...\n", getpid());
        read(pipefd[0], buffer, sizeof(buffer));
        printf("[Child] Received: %s\n", buffer);
        close(pipefd[0]);
    }
    else
    {
        printf("[ERROR] fork() failed\n");
    }

    return 0;
}
