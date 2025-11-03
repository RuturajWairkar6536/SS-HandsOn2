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
    printf("Caught signal: SIGPROF (Profiling Timer)\n");
    exit(0);
}

int main() {
    struct itimerval timer;
    signal(SIGPROF, handler);

    timer.it_value.tv_sec = 1;     // first after 1 sec
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;  // repeat every 1 sec
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_PROF, &timer, NULL);

    printf("Waiting for SIGPROF...\n");

    while (1) {
        for (volatile long i = 0; i < 100000000; i++); // burn CPU
    }
    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigprof.c -o sigprof
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigprof
Waiting for SIGPROF...
Caught signal: SIGPROF (Profiling Timer)
*/
