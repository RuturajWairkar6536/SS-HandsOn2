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
    printf("Caught signal: SIGALRM (from setitimer)\n");
    exit(0);
}

int main() {
    struct itimerval timer;
    signal(SIGALRM, handler);

    timer.it_value.tv_sec = 2;   // first trigger after 2 sec
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 0; // one-time timer
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    printf("Waiting for SIGALRM using setitimer...\n");
    while (1) {
        sleep(1);
    }
    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ nano sigalarm_itimer.c
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigalarm_itimer.c -o sigalarm_itimer
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigalarm_itimer
Waiting for SIGALRM using setitimer...
Caught signal: SIGALRM (from setitimer)
*/
