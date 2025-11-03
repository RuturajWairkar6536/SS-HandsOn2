/*
Name : 17
Author : Ruturaj Wairkar
Description : 17. Write a program to execute ls -l | wc.
a. use dup2
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // Child 1 → ls -l
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);   // redirect stdout to write end
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    if (fork() == 0) {
        // Child 2 → wc
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);    // redirect stdin to read end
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

ruturajwairkar@RuturajW:~/handson2/Exp17$ gcc pipe_dup2.c -o pipe_dup2
ruturajwairkar@RuturajW:~/handson2/Exp17$ ./pipe_dup2
      5      38     299
*/
