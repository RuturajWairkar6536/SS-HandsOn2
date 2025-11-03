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

void handler(int sig) {
    printf("Caught signal: SIGFPE (Floating Point Exception)\n");
    exit(1);
}

int main() {
    signal(SIGFPE, handler);

    printf("Triggering divide by zero...\n");
    int zero = 0;
    int x = 1 / zero;   // causes SIGFPE
    return 0;
}
/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ nano sigfpe.c
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigfpe.c -o sigfpe
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigfpe
Triggering divide by zero...
Caught signal: SIGFPE (Floating Point Exception)
*/
