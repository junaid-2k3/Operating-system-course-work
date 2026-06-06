#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
static int counter = 0; // this is a global variable that will be shared between the threads
void *thread_function(void *arg){
    printf("hello this is executed by a thread #%d\n", counter++);
    printf("process id is %d\n", getpid()); // this is the function that returns the process id of the calling thread
    printf("the thread id is %lu\n", pthread_self()); // this is the function that returns the thread id of the calling thread
    return NULL; // why a return  
}

int main(){
    pthread_t thread_1; // this is the variable that will hold the thread id
    pthread_t thread_2; // this is the variable that will hold the thread id
    pthread_create(&thread_1,NULL,thread_function,NULL);  //
    pthread_create(&thread_2,NULL,thread_function,NULL);  //
    // this is the function that creates a thread   
    thread_function(NULL); // this is the function that is executed by the main thread
    if(pthread_equal(thread_1, thread_1)){
        printf("the thread ids are equal\n");
    }
    else{
        printf("the thread ids are not equal\n");
    }
    pthread_join(thread_1,NULL);
    pthread_join(thread_2,NULL);
    printf("okey");
    return 0;
}