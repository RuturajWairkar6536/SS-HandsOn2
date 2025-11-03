/*
Name : 3
Author : Ruturaj Wairkar
Description : 3. Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>

int main() {
    struct rlimit limit;

    // Set file size limit to 1 KB
    limit.rlim_cur = 1024;   // soft limit (1 KB)
    limit.rlim_max = 2048;   // hard limit (2 KB)

    if (setrlimit(RLIMIT_FSIZE, &limit) != 0) {
        perror("setrlimit failed");
        exit(EXIT_FAILURE);
    }

    printf("File size limit set: soft = %ld bytes, hard = %ld bytes\n",
           (long)limit.rlim_cur, (long)limit.rlim_max);

    // Try creating/writing a file
    FILE *fp = fopen("test.txt", "w");
    if (!fp) {
        perror("fopen failed");
        exit(EXIT_FAILURE);
    }

    // Attempt to write more than 1KB
    char buffer[2048];
    for (int i = 0; i < sizeof(buffer); i++) buffer[i] = 'A';

    size_t written = fwrite(buffer, 1, sizeof(buffer), fp);
    printf("Bytes written: %zu\n", written);

    fclose(fp);
    return 0;
}

/* 
Output: 
ruturajwairkar@RuturajW:~/handson2/Exp3$ nano set_limiter.c
ruturajwairkar@RuturajW:~/handson2/Exp3$ gcc set_limiter.c -o set_limiter
ruturajwairkar@RuturajW:~/handson2/Exp3$ ./set_limiter
File size limit set: soft = 1024 bytes, hard = 2048 bytes
Bytes written: 2048
File size limit exceeded (core dumped)
ruturajwairkar@RuturajW:~/handson2/Exp3$ ^C
ruturajwairkar@RuturajW:~/handson2/Exp3$ ls -lh test.txt
-rw-rw-r-- 1 ruturajwairkar ruturajwairkar 1.0K Sep 20 14:19 test.txt
*/
