/*
Name : 8
Author : Ruturaj Wairkar
Description : 8. Write a separate program using signal system call to catch the following signals.

Date: 10th September 2025
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal: SIGINT (Ctrl + C)\n");
    exit(0);
}

int main() {
    signal(SIGINT, handler);

    printf("Running... Press Ctrl+C to send SIGINT\n");
    while (1) {
        sleep(1);
    }
    return 0;
}
/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigint.c -o sigint
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigint
Running... Press Ctrl+C to send SIGINT
^CCaught signal: SIGINT (Ctrl + C)
*/
