/*
Name : 1
Author : Ruturaj Wairkar
Description : Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
              c. ITIMER_PROF
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int signum) {
    printf("ITIMER_PROF fired!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGPROF, handler);

    // Interval: 10 sec
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;

    if (setitimer(ITIMER_PROF, &timer, NULL) == -1) {
        perror("setitimer");
        exit(1);
    }

    // Do some CPU + system calls
    while (1) {
        printf("Working...\n");
        sleep(1);
    }
}

/*
Output:

Terminal_1:
ruturajwairkar@RuturajW:~/handson2/Exp1$ gcc proftimer.c -o proftimer
ruturajwairkar@RuturajW:~/handson2/Exp1$ ./proftimer
Working...
Working...
Working...
Working...
Working...
Working...
Working...
Working...
Working...

Terminal_2:
ruturajwairkar@RuturajW:~/handson2/Exp1$ ps -e | grep proftimer
   4952 pts/0    00:00:00 proftimer
ruturajwairkar@RuturajW:~/handson2/Exp1$ kill 4952

