#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void wait_children(int n)
{
    for (int i = 0; i < n; i++)
        wait(NULL);
}

int main()
{
    // --tree no 1
    printf("\n--- tree # 1 ---\n");
    if (fork() == 0)
    {
        printf("Node 1 (ROOT) | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node 5 (LEAF) | PID=%d | PPID=%d\n", getpid(), getppid());
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node 3 (INNER) | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 4 (LEAF) | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait(NULL);
            exit(0);
        }
        wait_children(2);
        exit(0);
    }
    wait(NULL);

    // --TREE 2 ---
    printf("\n--- tree # 2 ---\n");
    if (fork() == 0)
    {
        printf("Node 6 (ROOT) | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node 9 (LEAF) | PID=%d | PPID=%d\n", getpid(), getppid());
            exit(0);
        }
        wait(NULL);
        exit(0);
    }
    wait(NULL);

    // --TREE 3 ---
    printf("\n--- tree # 3 ---\n");
    if (fork() == 0)
    {
        printf("Node 8 (ROOT) | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node 0 (INNER) | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 7 (LEAF) | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node 2 (LEAF) | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        wait(NULL);
        exit(0);
    }
    wait(NULL);

    // -tree 4
    printf("\n--- tree # 4 ---\n");
    if (fork() == 0)
    {
        printf("Node 10 | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node 6 | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 4 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node 8 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node 18 | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 15 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node 21 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        wait_children(2);
        exit(0);
    }
    wait(NULL);

    // -tree 5
    printf("\n--- tree # 5---\n");
    if (fork() == 0)
    {
        printf("Node A | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node B | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node D | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait(NULL);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node C | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node E | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node F | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        wait_children(2);
        exit(0);
    }
    wait(NULL);

    // --tree 6
    printf("\n--- tree # 6 ---\n");
    if (fork() == 0)
    {
        printf("Node A | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node B | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node E | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait(NULL);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node C | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node F | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node G | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node D | PID=%d | PPID=%d\n", getpid(), getppid());
            exit(0);
        }
        wait_children(3);
        exit(0);
    }
    wait(NULL);

    // --tree 7
    printf("\n--- tree # 7 ---\n");
    if (fork() == 0)
    {
        printf("Node A | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node B | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node E | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node F | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node C | PID=%d | PPID=%d\n", getpid(), getppid());
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node D | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node G | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node H | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        wait_children(3);
        exit(0);
    }
    wait(NULL);

    // --tree 8
    printf("\n--- tree # 8 ---\n");
    if (fork() == 0)
    {
        printf("Node 1 | PID=%d\n", getpid());
        if (fork() == 0)
        {
            printf("Node 2 | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 4 | PID=%d | PPID=%d\n", getpid(), getppid());
                if (fork() == 0)
                {
                    printf("Node 8 | PID=%d | PPID=%d\n", getpid(), getppid());
                    exit(0);
                }
                if (fork() == 0)
                {
                    printf("Node 9 | PID=%d | PPID=%d\n", getpid(), getppid());
                    exit(0);
                }
                wait_children(2);
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node 5 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        if (fork() == 0)
        {
            printf("Node 3 | PID=%d | PPID=%d\n", getpid(), getppid());
            if (fork() == 0)
            {
                printf("Node 6 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            if (fork() == 0)
            {
                printf("Node 7 | PID=%d | PPID=%d\n", getpid(), getppid());
                exit(0);
            }
            wait_children(2);
            exit(0);
        }
        wait_children(2);
        exit(0);
    }
    wait(NULL);

    printf("\nALL TREES FINISHED.\n");
    return 0;
}