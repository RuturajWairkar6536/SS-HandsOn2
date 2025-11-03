/*
Name : 7
Author : Ruturaj Wairkar
Description : 7. Write a simple program to print the created thread ids.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Function executed by each thread
void* thread_func(void* arg) {
    printf("Thread created with ID: %lu\n", pthread_self());
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    // Create three threads
    if (pthread_create(&t1, NULL, thread_func, NULL) != 0) {
        perror("Failed to create thread 1");
        exit(1);
    }
    if (pthread_create(&t2, NULL, thread_func, NULL) != 0) {
        perror("Failed to create thread 2");
        exit(1);
    }
    if (pthread_create(&t3, NULL, thread_func, NULL) != 0) {
        perror("Failed to create thread 3");
        exit(1);
    }

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("All threads finished execution.\n");
    return 0;
}
/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp7$ gcc threadids.c -o threadids
ruturajwairkar@RuturajW:~/handson2/Exp7$ ./threadids
Thread created with ID: 129316232885952
Thread created with ID: 129316224493248
Thread created with ID: 129316079793856
All threads finished execution.
*/
