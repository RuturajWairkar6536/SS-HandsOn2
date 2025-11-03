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
    printf("Caught signal: SIGALRM (from alarm)\n");
    exit(0);
}

int main() {
    signal(SIGALRM, handler);

    printf("Setting alarm for 3 seconds...\n");
    alarm(3);

    while (1) {
        sleep(1);
    }
    return 0;
}
/*Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ nano sigalarm_alarm.c
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigalarm_alarm.c -o sigalarm_alarm
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigalarm_alarm
Setting alarm for 3 seconds...
Caught signal: SIGALRM (from alarm)
*/
