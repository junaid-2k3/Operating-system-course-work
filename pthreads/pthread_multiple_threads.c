#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *print_thread_number(void *arg)
{
    long thread_number = (long)arg;
    printf("Thread number = %ld, Process ID = %d, Thread ID = %ld\n",
           thread_number, getpid(), pthread_self());
    return NULL;
}

int main(void)
{
    pthread_t threads[5];
    long i;

    for (i = 0; i < 5; i++)
    {
        pthread_create(&threads[i], NULL, print_thread_number, (void *)(i + 1));
    }

    for (i = 0; i < 5; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
