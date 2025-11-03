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
    printf("Caught signal: SIGSEGV (Segmentation Fault)\n");
    exit(1);
}

int main() {
    signal(SIGSEGV, handler);

    printf("Triggering segmentation fault...\n");
    int *ptr = NULL;
    *ptr = 10;   // causes SIGSEGV
    return 0;
}
/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp8$ gcc sigsegv.c -o sigsegv
ruturajwairkar@RuturajW:~/handson2/Exp8$ ./sigsegv
Triggering segmentation fault...
Caught signal: SIGSEGV (Segmentation Fault)
*/
