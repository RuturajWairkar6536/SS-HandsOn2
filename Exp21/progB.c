/*
Name : 21
Author : Ruturaj Wairkar
Description : 21. Write two programs so that both can communicate by FIFO -Use two way communications.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define SIZE 100

int main() {
    char buf[SIZE];
    int fd1, fd2;

    // Open fifo1 for reading, fifo2 for writing
    fd1 = open("fifo1", O_RDONLY);
    fd2 = open("fifo2", O_WRONLY);

    if (fd1 < 0 || fd2 < 0) {
        perror("open");
        exit(1);
    }

    while (1) {
        read(fd1, buf, SIZE);     // Receive from A
        printf("B: Got message -> %s\n", buf);

        printf("B: Enter reply: ");
        fflush(stdout);
        fgets(buf, SIZE, stdin);

        write(fd2, buf, SIZE);    // Send to A
    }

    close(fd1);
    close(fd2);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp21$ ./progB
B: Got message -> Hello IIITBians

B: Enter reply: Gather around guys
B: Got message -> Hope u all are enjoying

B: Enter reply: No, not at all
B: Got message -> Then leave

B: Enter reply: ^C
*/
