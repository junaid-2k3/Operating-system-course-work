#include <stdio.h>
#include <pthread.h>

volatile int counter = 0;
pthread_mutex_t myMutex;

void *mutex_testing(void *param)
{
    int thread_id = *(int *)param;

    for(int i = 0; i < 5; i++)
    {
        pthread_mutex_lock(&myMutex);

        counter++;
        printf("Thread %d: counter = %d\n", thread_id, counter);

        pthread_mutex_unlock(&myMutex);
    }

    return NULL;
}

int main()
{
    pthread_t thread1, thread2, thread3;

    int id1 = 1, id2 = 2, id3 = 3;

    pthread_mutex_init(&myMutex, NULL);

    pthread_create(&thread1, NULL, mutex_testing, &id1);
    pthread_create(&thread2, NULL, mutex_testing, &id2);
    pthread_create(&thread3, NULL, mutex_testing, &id3);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("Final counter value: %d\n", counter);

    pthread_mutex_destroy(&myMutex);

    return 0;
}