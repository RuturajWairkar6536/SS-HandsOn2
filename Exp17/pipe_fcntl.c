/*
Name : 17
Author : Ruturaj Wairkar
Description : 17. Write a program to execute ls -l | wc.
a. use fcntl
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // Child 1 → ls -l
        close(fd[0]);
        int newfd = fcntl(fd[1], F_DUPFD, STDOUT_FILENO);
        if (newfd == -1) {
            perror("fcntl");
            exit(1);
        }
        dup2(newfd, STDOUT_FILENO);
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    if (fork() == 0) {
        // Child 2 → wc
        close(fd[1]);
        int newfd = fcntl(fd[0], F_DUPFD, STDIN_FILENO);
        if (newfd == -1) {
            perror("fcntl");
            exit(1);
        }
        dup2(newfd, STDIN_FILENO);
        close(fd[0]);
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp17$ gcc pipe_fcntl.c -o pipe_fcntl
ruturajwairkar@RuturajW:~/handson2/Exp17$ ./pipe_fcntl
      7      56     447
*/
