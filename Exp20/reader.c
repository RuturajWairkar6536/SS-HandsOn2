/*
Name : 20
Author : Ruturaj Wairkar
Description : 20. Write two programs so that both can communicate by FIFO -Use one way communication.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;
    char *fifo = "myfifo";
    char buffer[100];

    // Open FIFO for reading
    fd = open(fifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read data from FIFO
    read(fd, buffer, sizeof(buffer));

    printf("Received message: %s\n", buffer);

    close(fd);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp20$ ./reader
Received message: HI I am Ruturaj

*/
