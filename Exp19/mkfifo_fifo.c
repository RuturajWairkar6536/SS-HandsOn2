/*
Name : 18
Author : Ruturaj Wairkar
Description : 
Date: 10th September 202519. Create a FIFO file by
a. mknod command
b. mkfifo command
c. use strace command to find out, which command (mknod or mkfifo) is better.
c. mknod system call
d. mkfifo library function
============================================================================
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    if (mkfifo("myfifo6", 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }
    printf("FIFO created using mkfifo library function\n");
    return 0;
}
