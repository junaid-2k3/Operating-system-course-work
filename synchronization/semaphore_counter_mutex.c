#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void *handler(void *ptr);

sem_t mutex;
int counter = 0;

int main(void)
{
    int ids[2] = {0, 1};
    pthread_t thread_a;
    pthread_t thread_b;

    sem_init(&mutex, 0, 1);

    pthread_create(&thread_a, NULL, handler, &ids[0]);
    pthread_create(&thread_b, NULL, handler, &ids[1]);

    pthread_join(thread_a, NULL);
    pthread_join(thread_b, NULL);

    sem_destroy(&mutex);
    return 0;
}

void *handler(void *ptr)
{
    int id = *(int *)ptr;

    printf("Thread %d: Waiting to enter critical section...\n", id);
    sem_wait(&mutex);

    printf("Thread %d: Inside critical section. Counter = %d\n", id, counter);
    counter++;
    printf("Thread %d: Counter incremented to %d. Leaving...\n", id, counter);

    sem_post(&mutex);
    return NULL;
}