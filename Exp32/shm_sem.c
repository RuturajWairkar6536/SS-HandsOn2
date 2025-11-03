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
#include <sys/shm.h>
#include <sys/ipc.h>
#include <semaphore.h>
#include <fcntl.h>      // <-- needed for O_CREAT
#include <unistd.h>

#define SHM_KEY 1234

int main() {
    int shmid = shmget(SHM_KEY, sizeof(int), 0666 | IPC_CREAT);
    if (shmid < 0) { perror("shmget"); exit(1); }

    int* shared_data = (int*)shmat(shmid, NULL, 0);
    if (shared_data == (void*)-1) { perror("shmat"); exit(1); }

    // Create/open a named semaphore
    sem_t* sem = sem_open("/shm_sem", O_CREAT, 0644, 1); // binary semaphore
    if (sem == SEM_FAILED) { perror("sem_open"); exit(1); }

    // Critical section
    sem_wait(sem);
    (*shared_data)++;
    printf("Shared memory updated value: %d\n", *shared_data);
    sem_post(sem);

    shmdt(shared_data);
    sem_close(sem);
    sem_unlink("/shm_sem"); // remove semaphore from system

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp32$ gcc shm_sem.c -o shm_sem
ruturajwairkar@RuturajW:~/handson2/Exp32$ ./shm_sem
Shared memory updated value: 1
*/
