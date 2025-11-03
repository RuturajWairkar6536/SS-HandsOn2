/*
Name : 29
Author : Ruturaj Wairkar
Description : 29. Write a program to remove the message queue.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <msqid>\n", argv[0]);
        exit(1);
    }

    int msqid = atoi(argv[1]);

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    printf("Message queue %d removed successfully.\n", msqid);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp29$ gcc rmmsg.c -o rmmsg
ruturajwairkar@RuturajW:~/handson2/Exp29$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x41077760 0          ruturajwai 666        0            0
0x0b180079 1          ruturajwai 644        0            0
0x000004d2 2          ruturajwai 644        100          1
0x41077782 3          ruturajwai 666        0            0

ruturajwairkar@RuturajW:~/handson2/Exp29$ ./rmmsg 2
Message queue 2 removed successfully.
ruturajwairkar@RuturajW:~/handson2/Exp29$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x41077760 0          ruturajwai 666        0            0
0x0b180079 1          ruturajwai 644        0            0
0x41077782 3          ruturajwai 666        0            0


