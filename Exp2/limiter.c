/*
Name : 2
Author : Ruturaj Wairkar
Description : 2. Write a program to print the system resource limits. Use getrlimit system call.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>

void print_limit(int resource, const char *name) {
    struct rlimit limit;

    if (getrlimit(resource, &limit) == -1) {
        perror("getrlimit");
        return;
    }

    printf("%-25s: ", name);

    if (limit.rlim_cur == RLIM_INFINITY)
        printf("Current = unlimited, ");
    else
        printf("Current = %ld, ", (long)limit.rlim_cur);

    if (limit.rlim_max == RLIM_INFINITY)
        printf("Max = unlimited\n");
    else
        printf("Max = %ld\n", (long)limit.rlim_max);
}

int main() {
    printf("=== System Resource Limits ===\n\n");

    print_limit(RLIMIT_CPU, "CPU time (seconds)");
    print_limit(RLIMIT_FSIZE, "File size (bytes)");
    print_limit(RLIMIT_DATA, "Data segment size (bytes)");
    print_limit(RLIMIT_STACK, "Stack size (bytes)");
    print_limit(RLIMIT_CORE, "Core file size (bytes)");
    print_limit(RLIMIT_RSS, "Resident set size (bytes)");
    print_limit(RLIMIT_NOFILE, "Open files");
    print_limit(RLIMIT_NPROC, "Number of processes");
    print_limit(RLIMIT_AS, "Address space (bytes)");
    print_limit(RLIMIT_MEMLOCK, "Locked memory (bytes)");
    print_limit(RLIMIT_LOCKS, "File locks");
    print_limit(RLIMIT_SIGPENDING, "Pending signals");
    print_limit(RLIMIT_MSGQUEUE, "POSIX message queue (bytes)");
    print_limit(RLIMIT_NICE, "Nice value");
    print_limit(RLIMIT_RTPRIO, "Realtime priority");
    print_limit(RLIMIT_RTTIME, "Realtime timeout (µs)");

    return 0;
}

/*
Output: 
ruturajwairkar@RuturajW:~/handson2/Exp2$ gcc limiter.c -o limiter
ruturajwairkar@RuturajW:~/handson2/Exp2$ ./limiter
=== System Resource Limits ===

CPU time (seconds)       : Current = unlimited, Max = unlimited
File size (bytes)        : Current = unlimited, Max = unlimited
Data segment size (bytes): Current = unlimited, Max = unlimited
Stack size (bytes)       : Current = 8388608, Max = unlimited
Core file size (bytes)   : Current = 0, Max = unlimited
Resident set size (bytes): Current = unlimited, Max = unlimited
Open files               : Current = 1024, Max = 1048576
Number of processes      : Current = 60488, Max = 60488
Address space (bytes)    : Current = unlimited, Max = unlimited
Locked memory (bytes)    : Current = 1997656064, Max = 1997656064
File locks               : Current = unlimited, Max = unlimited
Pending signals          : Current = 60488, Max = 60488
POSIX message queue (bytes): Current = 819200, Max = 819200
Nice value               : Current = 0, Max = 0
Realtime priority        : Current = 0, Max = 0
Realtime timeout (µs)   : Current = unlimited, Max = unlimited
*/
