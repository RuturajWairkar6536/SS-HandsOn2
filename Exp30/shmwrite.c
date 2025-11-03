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
#include <unistd.h>

#define SHM_SIZE 1024  // 1KB

int main() {
    key_t key = ftok("shmfile", 65);  // generate unique key
    int shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // attach with read/write permission
    char *str = (char*) shmat(shmid, NULL, 0);
    if (str == (char*) -1) {
        perror("shmat");
        exit(1);
    }

    printf("Writing data to shared memory...\n");
    strcpy(str, "Hello from Shared Memory!");

    printf("Data written: %s\n", str);

    // detach
    shmdt(str);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2$ gcc shmread.c -o shmread
ruturajwairkar@RuturajW:~/handson2$ ./shmread
Data read from shared memory: Hello from Shared Memory!
Trying to overwrite in SHM_RDONLY mode...
Segmentation fault (core dumped)
ruturajwairkar@RuturajW:~/handson2$ ipcs -m

------ Shared Memory Segments --------
key        shmid      owner      perms      bytes      nattch     status
0x00000000 9          ruturajwai 600        4194304    2          dest
0x00000000 65551      ruturajwai 600        524288     2          dest
0x00000000 24         ruturajwai 600        524288     2          dest
0x00000000 25         ruturajwai 600        4194304    2          dest
0x00000000 26         ruturajwai 600        67108864   2          dest
0x00000000 65564      ruturajwai 600        524288     2          dest
0x00000000 65568      ruturajwai 600        524288     2          dest
0xffffffff 65576      ruturajwai 666        1024       0
ruturajwairkar@RuturajW:~/handson2$ ipcrm -m 65576
ruturajwairkar@RuturajW:~/handson2$ ipcs -m

------ Shared Memory Segments --------
key        shmid      owner      perms      bytes      nattch     status
0x00000000 9          ruturajwai 600        4194304    2          dest
0x00000000 65551      ruturajwai 600        524288     2          dest
0x00000000 24         ruturajwai 600        524288     2          dest
0x00000000 25         ruturajwai 600        4194304    2          dest
0x00000000 26         ruturajwai 600        67108864   2          dest
0x00000000 65564      ruturajwai 600        524288     2          dest
0x00000000 65568      ruturajwai 600        524288     2          dest
*/
