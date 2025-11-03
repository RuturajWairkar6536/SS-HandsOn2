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
#include <string.h>

struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    key_t key = ftok("msgfile", 65);  // Generate unique key
    int msgid = msgget(key, 0666 | IPC_CREAT);

    struct msgbuf message;
    message.mtype = 1;

    strcpy(message.mtext, "Hello, this is a test message!");

    // Send the message
    msgsnd(msgid, &message, sizeof(message.mtext), 0);

    printf("Message sent: %s\n", message.mtext);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp27$ echo "test" > msgfile
ruturajwairkar@RuturajW:~/handson2/Exp27$ gcc sender.c -o sender
ruturajwairkar@RuturajW:~/handson2/Exp27$ gcc receiver.c -o receiver
ruturajwairkar@RuturajW:~/handson2/Exp27$ ./sender
Message sent: Hello, this is a test message!
ruturajwairkar@RuturajW:~/handson2/Exp27$ ./receiver
Receiving with flag = 0 (blocking)...
Received (flag=0): Hello, this is a test message!

Receiving with flag = IPC_NOWAIT (non-blocking)...
msgrcv (IPC_NOWAIT): No message of desired type
*/
