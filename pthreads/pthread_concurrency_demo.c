#include<pthread.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

void* func1(void* arg){
    while(1){
        printf("hello this is executed by a thread-1\n");
        sleep(1); ///
    }
    return NULL; // why a return 
}
void*func2(void* arg){
   while(1){
        printf("hello this is executed by a thread-2\n");
        sleep(1); ///
    }
    return NULL; // why a return
}

int main(){
    pthread_t thread_1, thread_2; // this is the variable that will hold the thread id
    pthread_create(&thread_1,NULL,func1,NULL);  //
    pthread_create(&thread_2,NULL,func2,NULL);  //
    pthread_join(thread_1,NULL);
    pthread_join(thread_2,NULL);
    printf("okey");
    return 0;
}