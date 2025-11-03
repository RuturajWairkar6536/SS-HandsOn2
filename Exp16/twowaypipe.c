/*
Name : 16
Author : Ruturaj Wairkar
Description : 16. Write a program to send and receive data from parent to child vice versa. Use two way
communication.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int pipe1[2]; // Parent -> Child
    int pipe2[2]; // Child -> Parent
    pid_t pid;
    char parent_msg[] = "Hello from Parent";
    char child_msg[] = "Hello from Child";
    char buffer[100];

    // Create two pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    else if (pid == 0) {
        // -------- CHILD PROCESS --------
        close(pipe1[1]); // Close write end of pipe1
        close(pipe2[0]); // Close read end of pipe2

        // Read from parent
        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // Send response to parent
        write(pipe2[1], child_msg, strlen(child_msg) + 1);

        close(pipe1[0]);
        close(pipe2[1]);
    }
    else {
        // -------- PARENT PROCESS --------
        close(pipe1[0]); // Close read end of pipe1
        close(pipe2[1]); // Close write end of pipe2

        // Send message to child
        write(pipe1[1], parent_msg, strlen(parent_msg) + 1);

        // Read response from child
        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(pipe1[1]);
        close(pipe2[0]);
    }
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp16$ gcc twowaypipe.c -o twowaypipe
ruturajwairkar@RuturajW:~/handson2/Exp16$ ./twowaypipe
Child received: Hello from Parent
Parent received: Hello from Child
*/
