#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

void *thread_function(void *arg){
    printf("created a detached thread\n");
    return NULL; // why a return 
}

// int main(){
//     pthread_t thread_1; // this is the variable that will hold the thread id
//     pthread_attr_t attr; // this is the variable that will hold the thread attributes
//     pthread_attr_init(&attr); // initialize the thread attributes
//     pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED); // set the thread to be detached
//     pthread_create(&thread_1,&attr,thread_function,NULL);  // this is the function that creates a thread   
//     pthread_attr_destroy(&attr); // destroy the thread attributes
//     sleep(1); // wait for the thread to finish
//     // printf("thread created successfully");
//     int n = pthread_join(thread_1,NULL); // this will return an error because the thread is detached
//     printf("pthread_join returned %d\n", n); // print the error code
//     return 0;
// }

int main(int argc, char **argv) {
pthread_attr_t attr; // Step 1: Declare attribute object
pthread_t thread;
printf("Creating a default thread attributes object...\n");
pthread_attr_init(&attr); // Step 2: Initialize with defaults
printf("Setting detach state to DETACHED...\n");
pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED); // Step 3: Set DETACHED
printf("Creating the thread with the new attributes...\n");
pthread_create(&thread, &attr, thread_function, NULL); // Step 4: Create thread
printf("Destroying the attribute object (no longer needed)...\n");
pthread_attr_destroy(&attr); // Step 5: Clean up attr
// pthread_join() will FAIL here because the thread is DETACHED
int rc = pthread_join(thread, NULL);
printf("pthread_join returned: %d (non-zero = expected failure)\n", rc);
printf("Main completed.\n");
return 0;
}