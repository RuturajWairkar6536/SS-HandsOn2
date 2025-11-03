/*
Name : 5
Author : Ruturaj Wairkar
Description : 5. Write a program to print the system limitation of
a. maximum length of the arguments to the exec family of functions.
b. maximum number of simultaneous process per user id.
c. number of clock ticks (jiffy) per second.
d. maximum number of open files
e. size of a page
f. total number of pages in the physical memory
g. number of currently available pages in the physical memory.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <sys/sysinfo.h>

int main() {
    // a. Maximum length of arguments to exec family
    long arg_max = sysconf(_SC_ARG_MAX);
    printf("a. Maximum length of arguments to exec family: %ld\n", arg_max);

    // b. Maximum number of simultaneous processes per user id
    long child_max = sysconf(_SC_CHILD_MAX);
    printf("b. Maximum number of simultaneous processes per user id: %ld\n", child_max);

    // c. Number of clock ticks (jiffy) per second
    long clk_tck = sysconf(_SC_CLK_TCK);
    printf("c. Number of clock ticks (jiffy) per second: %ld\n", clk_tck);

    // d. Maximum number of open files
    long open_max = sysconf(_SC_OPEN_MAX);
    printf("d. Maximum number of open files: %ld\n", open_max);

    // e. Size of a page
    long page_size = sysconf(_SC_PAGESIZE);
    printf("e. Size of a page: %ld bytes\n", page_size);

    // f. Total number of pages in the physical memory
    long total_pages = sysconf(_SC_PHYS_PAGES);
    printf("f. Total number of pages in physical memory: %ld\n", total_pages);

    // g. Number of currently available pages in the physical memory
    long avail_pages = sysconf(_SC_AVPHYS_PAGES);
    printf("g. Number of currently available pages in physical memory: %ld\n", avail_pages);

    return 0;
}

/* 
Output:
ruturajwairkar@RuturajW:~/handson2/Exp5$ gcc syslimits.c -o syslimits
ruturajwairkar@RuturajW:~/handson2/Exp5$ ./syslimits
a. Maximum length of arguments to exec family: 2097152
b. Maximum number of simultaneous processes per user id: 60488
c. Number of clock ticks (jiffy) per second: 100
d. Maximum number of open files: 1024
e. Size of a page: 4096 bytes
f. Total number of pages in physical memory: 3901676
g. Number of currently available pages in physical memory: 2550486
*/
