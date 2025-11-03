/*
Name : 11
Author : Ruturaj Wairkar
Description : 11. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal -
use sigaction system call.

Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Custom handler to demonstrate ignoring
void sigint_handler(int signum) {
    printf("SIGINT received but ignored for now!\n");
}

int main() {
    struct sigaction sa;

    // Step 1: Ignore SIGINT using sigaction
    sa.sa_handler = SIG_IGN;    // Ignore the signal
    sigemptyset(&sa.sa_mask);   // No additional signals blocked
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction - ignore");
        exit(EXIT_FAILURE);
    }

    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(10);   // Wait for user to test Ctrl+C

    // Step 2: Reset SIGINT to default action
    sa.sa_handler = SIG_DFL;   // Default action (terminate)
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction - default");
        exit(EXIT_FAILURE);
    }

    printf("SIGINT reset to default. Press Ctrl+C again to terminate.\n");

    // Infinite loop until user presses Ctrl+C
    while (1) {
        printf("Running...\n");
        sleep(2);
    }

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp11$ gcc sigint.c -o sigint
ruturajwairkar@RuturajW:~/handson2/Exp11$ ./sigint
SIGINT is now ignored. Try pressing Ctrl+C...
^C
SIGINT reset to default. Press Ctrl+C again to terminate.
Running...
Running...
Running...
Running...
Running...
Running...
Running...
Running...
Running...
Running...
Running...
Running...
^C
*/
