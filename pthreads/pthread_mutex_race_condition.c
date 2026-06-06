#include <pthread.h>
#include <stdio.h>

#define THREAD_COUNT 3
#define INCREMENTS_PER_THREAD 10000

volatile int counter = 0;
pthread_mutex_t myMutex;

void *increment_without_mutex(void *arg)
{
    int i;
    (void)arg;

    for (i = 0; i < INCREMENTS_PER_THREAD; i++)
    {
        counter++;
    }

    return NULL;
}

void *increment_with_mutex(void *arg)
{
    int i;
    (void)arg;

    for (i = 0; i < INCREMENTS_PER_THREAD; i++)
    {
        pthread_mutex_lock(&myMutex);
        counter++;
        pthread_mutex_unlock(&myMutex);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT]; // Array to hold thread identifiers1
    int i;
    counter = 0;

    
    printf("WITHOUT MUTEX (single run):\n");

    for (i = 0; i < THREAD_COUNT; i++)
    {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }

    for (i = 0; i < THREAD_COUNT; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Final counter = %d\n", counter);
    

    // pthread_mutex_init(&myMutex, NULL);
    // printf("WITH MUTEX (single run):\n");

    // for (i = 0; i < THREAD_COUNT; i++)
    // {
    //     pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    // }

    // for (i = 0; i < THREAD_COUNT; i++)
    // {
    //     pthread_join(threads[i], NULL);
    // }

    // printf("Final counter = %d\n", counter);
    // pthread_mutex_destroy(&myMutex);

    return 0;
}
