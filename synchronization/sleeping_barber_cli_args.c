#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
// ma'am i have formatted the code using vs-code formatter 
#define MAX_CUSTOMERS 25

sem_t waitingRoom;
sem_t barberChair;
sem_t barberPillow;
sem_t seatBelt;

int allDone = 0;

void *customer(void *number);
void *barber(void *junk);

int main(int argc, char *argv[])
{
    int numCustomers;
    int numChairs;
    int numbers[MAX_CUSTOMERS];
    pthread_t btid;
    pthread_t tid[MAX_CUSTOMERS];

    if (argc == 3)
    {
        numCustomers = atoi(argv[1]);
        numChairs = atoi(argv[2]);
    }
    else
    {
        printf("Usage: %s <customers> <chairs>\n", argv[0]);
        return 1;
    }

    if (numCustomers < 1 || numCustomers > MAX_CUSTOMERS || numChairs < 1)
    {
        printf("Error: customers must be 1-%d and chairs must be at least 1\n", MAX_CUSTOMERS);
        return 1;
    }

    sem_init(&waitingRoom, 0, numChairs);
    sem_init(&barberChair, 0, 1);
    sem_init(&barberPillow, 0, 0);
    sem_init(&seatBelt, 0, 0);

    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        numbers[i] = i;
    }

    pthread_create(&btid, NULL, barber, NULL);

    for (int i = 0; i < numCustomers; i++)
    {
        pthread_create(&tid[i], NULL, customer, &numbers[i]);
    }

    for (int i = 0; i < numCustomers; i++)
    {
        pthread_join(tid[i], NULL);
    }

    allDone = 1;
    sem_post(&barberPillow);
    pthread_join(btid, NULL);

    sem_destroy(&waitingRoom);
    sem_destroy(&barberChair);
    sem_destroy(&barberPillow);
    sem_destroy(&seatBelt);

    return 0;
}

void *customer(void *number)
{
    int num = *(int *)number;

    printf("Customer %d: Heading to the barber shop...\n", num);
    sleep(rand() % 5 + 1);
    printf("Customer %d: Arrived at shop.\n", num);

    if (sem_trywait(&waitingRoom) != 0)
    {
        if (errno == EAGAIN)
        {
            printf("Customer %d left - no available chair\n", num);
        }
        return NULL;
    }

    printf("Customer %d: Took a seat in the waiting room.\n", num);

    sem_wait(&barberChair);
    sem_post(&waitingRoom);

    printf("Customer %d: Waking the barber!\n", num);
    sem_post(&barberPillow);

    sem_wait(&seatBelt);
    sem_post(&barberChair);

    printf("Customer %d: Haircut done. Leaving shop.\n", num);
    return NULL;
}

void *barber(void *junk)
{
    while (!allDone)
    {
        printf("Barber: No customers. Going to sleep...\n");
        sem_wait(&barberPillow);

        if (!allDone)
        {
            printf("Barber: Customer arrived! Cutting hair...\n");
            sleep(3);
            printf("Barber: Done cutting.\n");
            sem_post(&seatBelt);
        }
        else
        {
            printf("Barber: Closing time. Going home.\n");
        }
    }

    return NULL;
}