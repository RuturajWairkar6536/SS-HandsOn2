/*
Name : 27
Author : Ruturaj Wairkar
Description : 27. Write a program to receive messages from the message queue.
a. with 0 as a flag
b. with IPC_NOWAIT as a flag
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
#include <errno.h>

struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    key_t key = ftok("msgfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);

    struct msgbuf message;

    printf("Receiving with flag = 0 (blocking)...\n");
    if (msgrcv(msgid, &message, sizeof(message.mtext), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
    printf("Received (flag=0): %s\n", message.mtext);

    printf("\nReceiving with flag = IPC_NOWAIT (non-blocking)...\n");
    if (msgrcv(msgid, &message, sizeof(message.mtext), 1, IPC_NOWAIT) == -1) {
        perror("msgrcv (IPC_NOWAIT)");
    } else {
        printf("Received (IPC_NOWAIT): %s\n", message.mtext);
    }

    return 0;
}
