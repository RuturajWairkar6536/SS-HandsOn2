/*
Name : 26
Author : Ruturaj Wairkar
Description : 26. Write a program to send messages to the message queue. Check $ipcs -q
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define KEY 1234   // key for message queue

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    int msgid;
    struct msg_buffer message;

    // create a message queue
    msgid = msgget(KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // prepare message
    message.msg_type = 1;  // type must be >0
    printf("Enter a message: ");
    fgets(message.msg_text, sizeof(message.msg_text), stdin);

    // send message
    if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent to queue (id=%d)\n", msgid);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp26$ gcc msgsend.c -o msgsend
ruturajwairkar@RuturajW:~/handson2/Exp26$ ./msgsend
Enter a message: How are You ?
Message sent to queue (id=2)
ruturajwairkar@RuturajW:~/handson2/Exp26$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x41077760 0          ruturajwai 666        0            0
0x0b180079 1          ruturajwai 644        0            0
0x000004d2 2          ruturajwai 666        100          1

*/
