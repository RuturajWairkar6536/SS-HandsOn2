/*
Name : 23
Author : Ruturaj Wairkar
Description : 23. Write a program to print the maximum number of files can be opened within a process and
size of a pipe (circular buffer).
Date: 10th September 2025
============================================================================
*/

#define _GNU_SOURCE  
#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>
#include <fcntl.h>

int main() {
    struct rlimit rl;
    getrlimit(RLIMIT_NOFILE, &rl);
    printf("Max open files (soft): %lu, (hard): %lu\n",
           (unsigned long)rl.rlim_cur, (unsigned long)rl.rlim_max);

    printf("sysconf(_SC_OPEN_MAX) = %ld\n", sysconf(_SC_OPEN_MAX));

    int fd[2];
    pipe(fd);
    int pipe_size = fcntl(fd[1], F_GETPIPE_SZ);
    printf("Pipe size (circular buffer): %d bytes\n", pipe_size);

    close(fd[0]);
    close(fd[1]);
    return 0;
}

/*
Output:
ruturajwairkar@RuturajW:~/handson2/Exp23$ gcc maxpiles_pipe.c -o maxpiles_pipe
ruturajwairkar@RuturajW:~/handson2/Exp23$ ./maxpiles_pipe
Max open files (soft): 1024, (hard): 1048576
sysconf(_SC_OPEN_MAX) = 1024
Pipe size (circular buffer): 65536 bytes
*/
