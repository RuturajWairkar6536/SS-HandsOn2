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

    // Open fifo1 for writing, fifo2 for reading
    fd1 = open("fifo1", O_WRONLY);
    fd2 = open("fifo2", O_RDONLY);

    if (fd1 < 0 || fd2 < 0) {
        perror("open");
        exit(1);
    }

    while (1) {
        printf("A: Enter message: ");
        fflush(stdout);
        fgets(buf, SIZE, stdin);

        write(fd1, buf, SIZE);   // Send to B
        read(fd2, buf, SIZE);    // Receive from B

        printf("A: Got reply -> %s\n", buf);
    }

    close(fd1);
    close(fd2);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp21$ gcc progA.c -o progA
ruturajwairkar@RuturajW:~/handson2/Exp21$ gcc progB.c -o progB
ruturajwairkar@RuturajW:~/handson2/Exp21$ mkfifo fifo1
ruturajwairkar@RuturajW:~/handson2/Exp21$ mkfifo fifo2
ruturajwairkar@RuturajW:~/handson2/Exp21$ ./progA
A: Enter message: Hello IIITBians
A: Got reply -> Gather around guys

A: Enter message: Hope u all are enjoying
A: Got reply -> No, not at all

A: Enter message: Then leave
A: Got reply -> Then leave

A: Enter message: ^C
*/
