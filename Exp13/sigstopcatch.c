/*
Name : 13
Author : Ruturaj Wairkar
Description : 13. Write two programs: first program is waiting to catch SIGSTOP signal, the second program
will send the signal (using kill system call). Find out whether the first program is able to catch
the signal or not.
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

/* Signal handler */
void handler(int sig) {
    printf("Caught signal %d\n", sig);
    fflush(stdout);
}

int main() {
    printf("[Receiver] PID = %d\n", getpid());

    /* Try to install handler for SIGSTOP */
    if (signal(SIGSTOP, handler) == SIG_ERR) {
        perror("signal");
    }

    /* Also catch SIGUSR1 for comparison */
    if (signal(SIGUSR1, handler) == SIG_ERR) {
        perror("signal");
    }

    printf("[Receiver] Waiting for signals...\n");

    while (1) {
        pause();  // Wait for signals
    }

    return 0;
}

/*
Output:

Terminal 1:
ruturajwairkar@RuturajW:~/handson2/Exp13$ gcc sigstopcatch.c -o sigstopcatch
ruturajwairkar@RuturajW:~/handson2/Exp13$ gcc sigstopsend.c -o sigstopsend
ruturajwairkar@RuturajW:~/handson2/Exp13$ ./sigstopcatch
[Receiver] PID = 4288
signal: Invalid argument
[Receiver] Waiting for signals...
Caught signal 10

[1]+  Stopped                 ./sigstopcatch

Terminal 2:
ruturajwairkar@RuturajW:~/handson2/Exp13$ ./sigstopsend 4288 10
[Sender] Sent signal 10 to process 4288
ruturajwairkar@RuturajW:~/handson2/Exp13$ ./sigstopsend 4288 19
[Sender] Sent signal 19 to process 4288

Terminal 1:
ruturajwairkar@RuturajW:~/handson2/Exp13$ ps -o pid,stat,cmd -p 4288
    PID STAT CMD
   4288 T    ./sigstopcatch
ruturajwairkar@RuturajW:~/handson2/Exp13$ kill -CONT 4288
ruturajwairkar@RuturajW:~/handson2/Exp13$
*/
