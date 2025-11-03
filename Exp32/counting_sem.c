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
#define NUM_RESOURCES 2

sem_t sem;  // counting semaphore

void* use_resource(void* arg) {
    sem_wait(&sem); // acquire resource
    printf("Thread %d is using a resource\n", *(int*)arg);
    sleep(1); // simulate work
    printf("Thread %d released resource\n", *(int*)arg);
    sem_post(&sem); // release resource
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&sem, 0, NUM_RESOURCES); // initialize counting semaphore

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, use_resource, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&sem);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp32$ gcc counting_sem.c -o counting_sem
ruturajwairkar@RuturajW:~/handson2/Exp32$ ./counting_sem
Thread 1 is using a resource
Thread 2 is using a resource
Thread 1 released resource
Thread 2 released resource
Thread 3 is using a resource
Thread 4 is using a resource
Thread 3 released resource
Thread 4 released resource
Thread 5 is using a resource
Thread 5 released resource
*/
