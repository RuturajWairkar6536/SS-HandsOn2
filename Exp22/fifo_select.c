/*
Name : 22
Author : Ruturaj Wairkar
Description : 22. Write a program to wait for data to be written into FIFO within 10 seconds, use select
system call with FIFO.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/stat.h>

int main() {
    const char *fifo = "myfifo";
    int fd;

    // Open FIFO for reading (non-blocking so open succeeds even if no writer yet)
    fd = open(fifo, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Prepare select()
    fd_set readfds;
    struct timeval tv;
    int retval;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    tv.tv_sec = 10;   // wait for 10 seconds
    tv.tv_usec = 0;

    printf("Waiting for data on FIFO for 10 seconds...\n");

    retval = select(fd + 1, &readfds, NULL, NULL, &tv);

    if (retval == -1) {
        perror("select");
        close(fd);
        exit(1);
    } else if (retval == 0) {
        printf("Timeout: No data written into FIFO within 10 seconds.\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            char buf[1024];
            int n = read(fd, buf, sizeof(buf) - 1);
            if (n > 0) {
                buf[n] = '\0';
                printf("Data received: %s\n", buf);
            } else {
                printf("FIFO opened, but no data written.\n");
            }
        }
    }

    close(fd);
    return 0;
}

/*
Output:

Terminal1:
ruturajwairkar@RuturajW:~/handson2/Exp22$ mkfifo myfifo
ruturajwairkar@RuturajW:~/handson2/Exp22$ ./fifo_select
Waiting for data on FIFO for 10 seconds...
Timeout: No data written into FIFO within 10 seconds.

ruturajwairkar@RuturajW:~/handson2/Exp22$ ./fifo_select
Waiting for data on FIFO for 10 seconds...
Data received: Hello Fifo!

Terminal2:
ruturajwairkar@RuturajW:~/handson2/Exp22$ echo "Hello Fifo!" >myfifo

*/
