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
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    if (mknod("myfifo5", S_IFIFO | 0666, 0) == -1) {
        perror("mknod");
        exit(1);
    }
    printf("FIFO created using mknod system call\n");
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp19ND$ nano mknod_fifo.c
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ gcc mknod_fifo.c -o mknod_fifo
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ ./mknod_fifo
FIFO created using mknod system call

prw-rw-r-- 1 ruturajwairkar ruturajwairkar     0 Oct  1 22:55 myfifo5
*/
