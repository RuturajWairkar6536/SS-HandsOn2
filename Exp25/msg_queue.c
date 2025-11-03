/*
Name : 25
Author : Ruturaj Wairkar
Description : 25. Write a program to print a message queue's (use msqid_ds and ipc_perm structures)
a. access permission
b. uid, gid
c. time of last message sent and received
d. time of last change in the message queue
d. size of the queue
f. number of messages in the queue
g. maximum number of bytes allowed
h. pid of the msgsnd and msgrcv
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <msqid>\n", argv[0]);
        return 1;
    }

    int msqid = atoi(argv[1]);
    struct msqid_ds buf;

    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl");
        return 1;
    }

    printf("Access Permission : %o\n", buf.msg_perm.mode);
    printf("UID : %d  GID : %d\n", buf.msg_perm.uid, buf.msg_perm.gid);
    printf("Last msgsnd time : %s", buf.msg_stime ? ctime(&buf.msg_stime) : "Never\n");
    printf("Last msgrcv time : %s", buf.msg_rtime ? ctime(&buf.msg_rtime) : "Never\n");
    printf("Last change time : %s", ctime(&buf.msg_ctime));
    printf("Current size     : %lu bytes\n", (unsigned long)buf.__msg_cbytes);
    printf("No. of messages  : %lu\n", (unsigned long)buf.msg_qnum);
    printf("Max bytes allowed: %lu\n", (unsigned long)buf.msg_qbytes);
    printf("PID of msgsnd    : %d\n", buf.msg_lspid);
    printf("PID of msgrcv    : %d\n", buf.msg_lrpid);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp25$ gcc msg_queue.c -o msg_queue
ruturajwairkar@RuturajW:~/handson2/Exp25$ ./msg_queue

ruturajwairkar@RuturajW:~/handson2/Exp25$ ipcmk -Q
Message queue id: 1
ruturajwairkar@RuturajW:~/handson2/Exp25$ ./msg_queue 1
Access Permission : 644
UID : 1000  GID : 1000
Last msgsnd time : Never
Last msgrcv time : Never
Last change time : Tue Sep 30 09:01:37 2025
Current size     : 0 bytes
No. of messages  : 0
Max bytes allowed: 16384
PID of msgsnd    : 0
PID of msgrcv    : 0
*/
