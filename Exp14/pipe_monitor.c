/*
Name : 14
Author : Ruturaj Wairkar
Description : 14. Write a simple program to create a pipe, write to the pipe, read from pipe and display on
the monitor.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd[2];   // fd[0] for reading, fd[1] for writing
    char write_msg[] = "Hello from pipe!";
    char read_msg[100];

    // Create pipe
    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    // Write to pipe
    write(fd[1], write_msg, strlen(write_msg) + 1);

    // Read from pipe
    read(fd[0], read_msg, sizeof(read_msg));

    // Display message on monitor
    printf("Message read from pipe: %s\n", read_msg);

    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp14$ gcc pipe_monitor.c -o pipe_monitor
ruturajwairkar@RuturajW:~/handson2/Exp14$ ./pipe_monitor
Message read from pipe: Hello from pipe!
*/
