/*
Name : 24
Author : Ruturaj Wairkar
Description : 24. Write a program to create a message queue and print the key and message queue id.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

int main() {
    key_t key;
    int msgid;

    // Generate unique key
    key = ftok("msgqueue_create.c", 65);   // File + project id
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message Queue Key : %d\n", key);
    printf("Message Queue ID  : %d\n", msgid);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp24$ gcc msgqueue_create.c -o msgqueue_create
ruturajwairkar@RuturajW:~/handson2/Exp24$ ./msgqueue_create
Message Queue Key : 1091008352
Message Queue ID  : 0

ruturajwairkar@RuturajW:~/handson2/Exp24$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x41077760 0          ruturajwai 666        0            0


*/
