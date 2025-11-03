#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd;
    char *fifo = "myfifo";
    char buffer[100];

    // Open FIFO for writing
    fd = open(fifo, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    printf("Enter message to send: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Write message into FIFO
    write(fd, buffer, strlen(buffer) + 1);

    close(fd);
    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp20$ ./writer
HI I am Ruturaj
Enter message to send: ruturajwairkar@RuturajW:~/handson2/Exp20$

*/
