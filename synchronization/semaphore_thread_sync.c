#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>  // For intptr_t to safely cast int to pointer

// wait() is locking 
// post() is unlocking 
volatile int counter = 0;  // Shared counter variable
void *thread_function(void *arg);  // Function prototype for thread function
sem_t sema;  // Declare a semaphore
int main(){

    pthread_t threads[10];  // Array to hold thread identifier
    sem_init(&sema, 0, 1);  // Initialize the semaphore with a value of 1

    for(int i = 0; i < 10; i++) {
        // FIX: Cast int to intptr_t first, then to void*
        // Issue: Direct (void*)i loses information on 64-bit systems (int=4 bytes, pointer=8 bytes)
        // Solution: Use intptr_t as intermediate type for safe int<->pointer conversion
        pthread_create(&threads[i], NULL, thread_function, (void *)(intptr_t)i);  // Create threads
    }
    
    return 0;
}   

void *thread_function(void *arg) {
    sem_wait(&sema);  // Wait (decrement) the semaphore
    // FIX: Cast back from pointer to int using intptr_t (arg is NOT a real pointer, so don't dereference)
    printf("Semaphore locked by thread %ld.\n", (int)(intptr_t)arg);
    counter++;  // Increment the shared counter
    sem_post(&sema);  // Post (increment) the semaphore
    // FIX: Same casting fix as above - convert pointer back to int safely
    printf("Semaphore unlocked by thread %ld.\n", (int)(intptr_t)arg);
    return NULL;
}