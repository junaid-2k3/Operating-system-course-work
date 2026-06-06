#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *hello_thread(void *arg)
{
    (void)arg;
    printf("Hello from thread! Process ID = %d, Thread ID = %ld\n", getpid(), pthread_self());
    return NULL;
}

int main(void)
{
    pthread_t thread;

    pthread_create(&thread, NULL, hello_thread, NULL);
    pthread_join(thread, NULL);

    return 0;
}
