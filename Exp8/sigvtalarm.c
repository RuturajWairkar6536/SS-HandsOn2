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
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal: SIGVTALRM (Virtual Timer)\n");
    exit(0);
}

int main() {
    struct itimerval timer;
    signal(SIGVTALRM, handler);

    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 500000;   // first in 0.5 sec
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 500000; // repeat every 0.5 sec

    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    printf("Waiting for SIGVTALRM...\n");

    while (1) {
        // busy loop (consumes CPU time → virtual timer)
    }
    return 0;
}

/*
Output:
uturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigvtalarm.c -o sigvtalarm
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigvtalarm
Waiting for SIGVTALRM...
Caught signal: SIGVTALRM (Virtual Timer)
*/
