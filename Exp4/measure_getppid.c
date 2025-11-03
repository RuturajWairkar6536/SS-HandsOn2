/*
Name : 4
Author : Ruturaj Wairkar
Description : 4. Write a program to measure how much time is taken to execute 100 getppid ( )
system call. Use time stamp counter.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// Inline assembly for rdtsc
static __inline__ unsigned long long rdtsc(void) {
    unsigned hi, lo;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((unsigned long long)lo) | (((unsigned long long)hi) << 32);
}

int main() {
    unsigned long long start, end;
    int i;

    // Start timestamp
    start = rdtsc();

    // Execute getppid() 100 times
    for (i = 0; i < 100; i++) {
        getppid();
    }

    // End timestamp
    end = rdtsc();

    printf("CPU cycles taken for 100 getppid() calls: %llu\n", end - start);
    printf("Average cycles per getppid() call: %llu\n", (end - start) / 100);

    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp4$ nano measure_getppid.c 
ruturajwairkar@RuturajW:~/handson2/Exp4$ gcc measure_getppid.c -o measure_getppid
ruturajwairkar@RuturajW:~/handson2/Exp4$ ./measure_getppid
CPU cycles taken for 100 getppid() calls: 543649
Average cycles per getppid() call: 5436
*/
