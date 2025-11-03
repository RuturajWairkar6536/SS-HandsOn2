/*
Name : 1
Author : Ruturaj Wairkar
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
              b. ITIMER_VIRTUAL
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int signum) {
    printf("ITIMER_VIRTUAL fired!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    // Interval: 10 sec
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;

    if (setitimer(ITIMER_VIRTUAL, &timer, NULL) == -1) {
        perror("setitimer");
        exit(1);
    }

    // Keep CPU busy, otherwise ITIMER_VIRTUAL won’t decrement
    while (1);
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp1$ gcc virtualtimer.c -o virtualtimer
ruturajwairkar@RuturajW:~/handson2/Exp1$ ./virtualtimer
ITIMER_VIRTUAL fired!
ITIMER_VIRTUAL fired!
Terminated
*/
