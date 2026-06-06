#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *thread_function(void *arg)
{
    int num = *(int *)arg;

    if(num == 0)
    {
        printf("Thread exiting without value\n");
        pthread_exit(NULL);
    }

    int *result = malloc(sizeof(int));
    *result = num;

    printf("Thread exiting with return value %d\n", num);

    return result;
}

int main()
{
    pthread_t thread_1;
    int num;

    printf("Enter a number (0 = no return): ");
    scanf("%d", &num);

    pthread_create(&thread_1, NULL, thread_function, &num);

    void *result;
    pthread_join(thread_1, &result);

    if(result == NULL)
    {
        printf("Thread returned no value\n");
    }
    else
    {
        printf("Returned value = %d\n", *(int *)result);
        free(result);
    }

    return 0;
}