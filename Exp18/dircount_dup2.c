/*
Name : 18
Author : Ruturaj Wairkar
Description : 18. Write a program to find out total number of directories on the pwd.
execute ls -l | grep ^d | wc ? Use only dup2.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int pipe1[2], pipe2[2];

    // Create first pipe
    if (pipe(pipe1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }

    // Fork first child: ls -l
    if (fork() == 0) {
        dup2(pipe1[1], STDOUT_FILENO);   // redirect stdout → pipe1 write end
        close(pipe1[0]);                 // close unused read end
        close(pipe1[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls failed");
        exit(1);
    }

    // Create second pipe
    if (pipe(pipe2) == -1) {
        perror("pipe2 failed");
        exit(1);
    }

    // Fork second child: grep ^d
    if (fork() == 0) {
        dup2(pipe1[0], STDIN_FILENO);    // stdin ← pipe1 read end
        dup2(pipe2[1], STDOUT_FILENO);   // stdout → pipe2 write end
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep failed");
        exit(1);
    }

    // Fork third child: wc -l
    if (fork() == 0) {
        dup2(pipe2[0], STDIN_FILENO);    // stdin ← pipe2 read end
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc failed");
        exit(1);
    }

    // Parent: close all pipe ends
    close(pipe1[0]); close(pipe1[1]);
    close(pipe2[0]); close(pipe2[1]);

    // Wait for all children
    while (wait(NULL) > 0);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp18$ gcc dircount_dup2.c -o dircount_dup2
ruturajwairkar@RuturajW:~/handson2/Exp18$ ./dircount_dup2
0
ruturajwairkar@RuturajW:~/handson2/Exp18$ ls -l | grep ^d | wc -l
0
ruturajwairkar@RuturajW:~/handson2/Exp18$
0
*/
