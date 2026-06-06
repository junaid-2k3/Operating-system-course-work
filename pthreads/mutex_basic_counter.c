#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

volatile int counter = 0; // Shared variable — ALL threads read/write this
pthread_mutex_t myMutex;  // Global mutex — ALL threads use this same lock
void *thread_function(void *arg){
    int thread_id = (int)arg; // Get the thread ID from the argument
    pthread_mutex_lock(&myMutex); // LOCK — only I can touch counter now
    counter++;
    printf("Thread %d: counter = %d\n", thread_id, counter);
    pthread_mutex_unlock(&myMutex); // UNLOCK — next thread can go in
    return NULL; // why a return
}
int main(){
    pthread_t thread1, thread2, thread3;
    pthread_mutex_init(&myMutex, 0); // Initialize the mutex
    // Create 3 threads — each gets its own ID (1, 2, 3)
    pthread_create(&thread1, 0, thread_function, (void *)1);
    pthread_create(&thread2, 0, thread_function, (void *)2);
    pthread_create(&thread3, 0, thread_function, (void *)3);
    pthread_join(thread1, 0);
    pthread_join(thread2, 0);
    pthread_join(thread3, 0);
    printf("Final counter value: %d (should always be 15)\n", counter);
    pthread_mutex_destroy(&myMutex); // Clean up
    return 0;
}