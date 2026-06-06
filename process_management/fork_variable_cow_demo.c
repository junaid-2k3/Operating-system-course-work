
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
int main()
{
    int x = 10;
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }
    if (pid == 0)
    {           /* ── CHILD ── */
        x = 99; /* changes only child's copy */
        printf("Child (PID %d): x = %d\n", getpid(), x);
    }
    else
    {                                                     /* ── PARENT ── */
        wait(NULL);                                       /* wait for child to finish */
        printf("Parent (PID %d): x = %d\n", getpid(), x); /* still 10 */
    }
    return 0;
}
/* Expected output:
Child (PID 1001): x = 99
Parent (PID 1000): x = 10 */