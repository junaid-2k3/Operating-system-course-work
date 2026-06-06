#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// thread creation 
// first you create a function , yani the task that the thread will perfoem 

void *thread_function(void *arg){
    printf("hello this is executed by a thread\n");
    return NULL; // why a return 
}
void *thread_square_function(void *arg){
    int num= *(int *)arg; // convert the argument to an integer
   int * result = malloc(sizeof(int)); // allocate memory for the result
   *result = num * num; // calculate the square and store it in the result
   return result; // return the pointer to the result
}
int main(){
pthread_t thread_1; // this is the variable that will hold the thread id
pthread_t thread_2; // this is the variable that will hold the thread id

int status = pthread_create(&thread_1,NULL,thread_function,NULL);  //
// this is the function that creates a thread   
int num=5;
pthread_create(&thread_2,NULL,thread_square_function,&num);  //
// this is the function that creates a thread
pthread_join(thread_1,NULL);
void *result; // the variable that will hold the result of the thread
// the second argument in the pthread_join function is a pointer to a pointer , that recive the return value from the thread function 
pthread_join(thread_2,&result);  // wait for the thread to finish and get the result
printf("the square of the number is %d\n",*(int*)result);
// pthread_join(thread_2,NULL);
printf("thread created successfully");
return 0;
}