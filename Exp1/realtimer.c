/*
Name : 1
Author : Ruturaj Wairkar
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
              a. ITIMER_REAL
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int signum) {
    printf("ITIMER_REAL fired!\n");
}

int main() {
    struct itimerval timer;

    // Install handler for SIGALRM
    signal(SIGALRM, handler);

    // Interval: 10 sec
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    // First expiration: 10 sec
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;

    // Start the timer
    if (setitimer(ITIMER_REAL, &timer, NULL) == -1) {
        perror("setitimer");
        exit(1);
    }

    while (1) pause();
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp1$ gcc realtimer.c -o realtimer
ruturajwairkar@RuturajW:~/handson2/Exp1$ ./realtimer
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
ITIMER_REAL fired!
Terminated

*/
