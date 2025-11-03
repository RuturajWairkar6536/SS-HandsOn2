/*
Name : 9
Author : Ruturaj Wairkar
Description : 9. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT
signal - Use signal system call.

Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    printf("Process ID: %d\n", getpid());

    // Step 1: Ignore SIGINT
    signal(SIGINT, SIG_IGN);
    printf("SIGINT signal is now ignored. Try pressing Ctrl+C...\n");
    sleep(10);

    // Step 2: Reset SIGINT to default action
    signal(SIGINT, SIG_DFL);
    printf("\nSIGINT reset to default. Press Ctrl+C again to terminate.\n");

    // Wait so user can test
    while (1) {
        printf("Running... Press Ctrl+C now to exit.\n");
        sleep(3);
    }

    return 0;
}
/* 
Output:
ruturajwairkar@RuturajW:~/handson2/Exp9$ nano sigint_ignore_reset.c
ruturajwairkar@RuturajW:~/handson2/Exp9$ gcc sigint_ignore_reset.c -o sigint_ignore_reset
ruturajwairkar@RuturajW:~/handson2/Exp9$ ./sigint_ignore_reset
Process ID: 7442
SIGINT signal is now ignored. Try pressing Ctrl+C...
^C

SIGINT reset to default. Press Ctrl+C again to terminate.
Running... Press Ctrl+C now to exit.
Running... Press Ctrl+C now to exit.
^C
*/
