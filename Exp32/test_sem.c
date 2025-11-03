/*
Name : 32
Author : Ruturaj Wairkar
Description : 32. Write a program to implement semaphore to protect any critical section.
a. rewrite the ticket number creation program using semaphore
b. protect shared memory from concurrent write access
c. protect multiple pseudo resources ( may be two) using counting semaphore
d. remove the created semaphore
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_THREADS 5

int ticket_number = 0;        // shared resource
sem_t sem;                     // semaphore

void* generate_ticket(void* arg) {
    sem_wait(&sem);            // enter critical section
    ticket_number++;
    printf("Thread %d generated ticket number: %d\n", *(int*)arg, ticket_number);
    sem_post(&sem);            // leave critical section
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&sem, 0, 1);      // initialize binary semaphore

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, generate_ticket, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&sem);          // remove semaphore
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp32$ gcc test_sem.c -o test_sem
ruturajwairkar@RuturajW:~/handson2/Exp32$ ./test_sem
Thread 1 generated ticket number: 1
Thread 3 generated ticket number: 2
Thread 2 generated ticket number: 3
Thread 4 generated ticket number: 4
Thread 5 generated ticket number: 5
*/
