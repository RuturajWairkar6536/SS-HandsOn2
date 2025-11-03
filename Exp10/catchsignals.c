/*
Name : 10
Author : Ruturaj Wairkar
Description : 10. Write a separate program using sigaction system call to catch the following signals.
a. SIGSEGV
b. SIGINT
c. SIGFPE

Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Custom handler function
void handler(int signum) {
    if (signum == SIGSEGV) {
        printf("Caught SIGSEGV: Segmentation Fault detected!\n");
        exit(1);  // Exit safely
    }
    else if (signum == SIGINT) {
        printf("Caught SIGINT: Ctrl+C pressed!\n");
        // Do not exit immediately, just ignore once
    }
    else if (signum == SIGFPE) {
        printf("Caught SIGFPE: Arithmetic Exception (like divide by zero)!\n");
        exit(1);  // Exit safely
    }
}

int main() {
    struct sigaction sa;

    sa.sa_handler = handler;       // Set handler
    sigemptyset(&sa.sa_mask);      // No additional signals blocked
    sa.sa_flags = 0;               // Default behavior

    // Register handlers
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGFPE, &sa, NULL);

    printf("Process ID: %d\n", getpid());
    printf("Handlers installed. Try:\n");
    printf("  - Press Ctrl+C (SIGINT)\n");
    printf("  - Force divide by zero for SIGFPE\n");
    printf("  - Access invalid memory for SIGSEGV\n\n");

    // Example to trigger SIGFPE (uncomment if you want to test automatically)
    // int x = 1 / 0;

    // Example to trigger SIGSEGV (uncomment if you want to test automatically)
    // int *p = NULL;
    // *p = 10;

    // Keep running to allow user interaction
    while (1) {
        printf("Running... Press Ctrl+C or cause an error.\n");
        sleep(3);
    }

    return 0;
}
/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp10$ nano catchsignals.c
ruturajwairkar@RuturajW:~/handson2/Exp10$ gcc catchsignals.c -o catchsignals
ruturajwairkar@RuturajW:~/handson2/Exp10$ ./catchsignals
Process ID: 7483
Handlers installed. Try:
  - Press Ctrl+C (SIGINT)
  - Force divide by zero for SIGFPE
  - Access invalid memory for SIGSEGV

Running... Press Ctrl+C or cause an error.
Running... Press Ctrl+C or cause an error.
^CCaught SIGINT: Ctrl+C pressed!
Running... Press Ctrl+C or cause an error.
Running... Press Ctrl+C or cause an error.
Running... Press Ctrl+C or cause an error.
^CCaught SIGINT: Ctrl+C pressed!
*/
