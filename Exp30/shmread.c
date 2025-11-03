/*
Name : 30
Author : Ruturaj Wairkar
Description : 30. Write a program to create a shared memory.
a. write some data to the shared memory
b. attach with O_RDONLY and check whether you are able to overwrite.
c. detach the shared memory
d. remove the shared memory
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

#define SHM_SIZE 1024

int main() {
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, SHM_SIZE, 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // attach with read-only
    char *str = (char*) shmat(shmid, NULL, SHM_RDONLY);
    if (str == (char*) -1) {
        perror("shmat");
        exit(1);
    }

    printf("Data read from shared memory: %s\n", str);

    printf("Trying to overwrite in SHM_RDONLY mode...\n");
    strcpy(str, "New Data");   // ⚠️ this should cause Segmentation fault
    printf("Overwrite attempt done!\n");

    // detach
    shmdt(str);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2$ ./shmwrite
Writing data to shared memory...
Data written: Hello from Shared Memory!
*/
