#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_CUSTOMERS 25

sem_t waitingRoom;
sem_t barberChair;
sem_t barberPillow;
sem_t seatBelt;

int allDone = 0;

void *customer(void *number); // function prototype
void *barber(void *junk);  // function prototype1

int main(void)
{
    int numCustomers;
    int numChairs;
    int numbers[MAX_CUSTOMERS];
    pthread_t btid;
    pthread_t tid[MAX_CUSTOMERS];

    printf("Enter number of customers (max 25): ");
    scanf("%d", &numCustomers);
    printf("Enter number of waiting chairs: ");
    scanf("%d", &numChairs);

    if (numCustomers > MAX_CUSTOMERS)
    {
        printf("Error: Max customers is %d\n", MAX_CUSTOMERS);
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

    sem_wait(&waitingRoom);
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