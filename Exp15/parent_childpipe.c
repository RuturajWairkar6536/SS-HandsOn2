/*
Name : 15
Author : Ruturaj Wairkar
Description : 15. Write a simple program to send some data from parent to the child process.
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd[2];   // file descriptors for pipe: fd[0] = read end, fd[1] = write end
    pid_t pid;
    char msg[] = "Hello from Parent!";
    char buffer[100];

    // Create pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Create child process
    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        close(fd[1]); // Close write end, child only reads
        read(fd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        close(fd[0]);
    }
    else {
        // Parent process
        close(fd[0]); // Close read end, parent only writes
        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
    }

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp15$ nano parent_childpipe.c
ruturajwairkar@RuturajW:~/handson2/Exp15$ gcc parent_childpipe.c -o parent_childpipe
ruturajwairkar@RuturajW:~/handson2/Exp15$ ./parent_childpipe
Child received: Hello from Parent!
*/
