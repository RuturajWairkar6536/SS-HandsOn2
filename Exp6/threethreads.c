/*
Name : 6
Author : Ruturaj Wairkar
Description :6. Write a simple program to create three threads.
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Thread function
void* thread_function(void* arg) {
    int thread_id = *((int*)arg);
    printf("Thread %d is running (TID: %lu)\n", thread_id, pthread_self());
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    int thread_ids[3];
    int i;

    // Create 3 threads
    for (i = 0; i < 3; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution.\n");
    return 0;
}

/*Output:

ruturajwairkar@RuturajW:~/handson2/Exp6$ gcc threethreads.c -o threethreads
ruturajwairkar@RuturajW:~/handson2/Exp6$ ./threethreads
Thread 1 is running (TID: 127410978682560)
Thread 3 is running (TID: 127410961897152)
Thread 2 is running (TID: 127410970289856)
All threads finished execution.

*/
