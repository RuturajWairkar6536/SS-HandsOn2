/*
Name : 12
Author : Ruturaj Wairkar
Description : 12. Write a program to create an orphan process. Use kill system call to send SIGKILL signal to
the parent process from the child process.
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid > 0) {
        /* Parent process */
        printf("[parent] PID=%d, child PID=%d — parent will sleep (and get killed by child)\n",
               (int)getpid(), (int)pid);
        /* Keep parent alive long enough to be killed by child */
        for (int i = 0; i < 10; ++i) {
            printf("[parent] tick %d (still alive)\n", i+1);
            sleep(1);
        }
        /* If not killed, exit normally */
        printf("[parent] finished sleeping — exiting normally\n");
        return 0;
    } else {
        /* Child process */
        pid_t ppid = getppid();
        printf("[child] PID=%d, parent PID=%d — will send SIGKILL to parent now\n",
               (int)getpid(), (int)ppid);

        /* send SIGKILL to parent */
        if (kill(ppid, SIGKILL) == -1) {
            perror("[child] kill");
            /* If kill fails (e.g., parent already gone), continue */
        } else {
            printf("[child] SIGKILL sent to parent PID=%d\n", (int)ppid);
        }

        /* Give kernel time to adopt the child (re-parenting) */
        sleep(2);

        /* After parent is killed, child should be adopted (ppid becomes 1 or systemd PID) */
        printf("[child] after sleep: new parent PID=%d\n", (int)getppid());

        /* Keep child running a bit so you can inspect process tree (ps) if you want */
        printf("[child] sleeping a few more seconds so you can inspect process table...\n");
        sleep(5);

        printf("[child] done — exiting\n");
        return 0;
    }
}

