/*
Name : 31
Author : Ruturaj Wairkar
Description : 31. Write a program to create a semaphore and initialize value to the semaphore.
a. create a binary semaphore
b. create a counting semaphore
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>

union semun {
    int val;                // Value for SETVAL
    struct semid_ds *buf;   // Buffer for IPC_STAT, IPC_SET
    unsigned short *array;  // Array for GETALL, SETALL
};

int main() {
    key_t key;
    int semid;
    union semun u;

    // Generate unique key
    key = ftok(".", 'S');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // --------- Binary Semaphore (0 or 1) ----------
    semid = semget(key, 1, IPC_CREAT | 0666); // 1 semaphore
    if (semid == -1) {
        perror("semget - binary");
        exit(1);
    }

    u.val = 1; // Initialize binary semaphore to 1
    if (semctl(semid, 0, SETVAL, u) == -1) {
        perror("semctl - binary");
        exit(1);
    }

    printf("Binary semaphore created with id = %d and value = %d\n", semid, u.val);

    // --------- Counting Semaphore (e.g., max 5) ----------
    semid = semget(key+1, 1, IPC_CREAT | 0666); // 1 semaphore for counting
    if (semid == -1) {
        perror("semget - counting");
        exit(1);
    }

    u.val = 5; // Initialize counting semaphore to 5
    if (semctl(semid, 0, SETVAL, u) == -1) {
        perror("semctl - counting");
        exit(1);
    }

    printf("Counting semaphore created with id = %d and initial value = %d\n", semid, u.val);

    return 0;
}
