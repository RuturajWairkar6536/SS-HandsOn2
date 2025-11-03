/*
Name : 28
Author : Ruturaj Wairkar
Description : 28. Write a program to change the exiting message queue permission. (use msqid_ds structure)
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <msqid> <octal_mode>\n", argv[0]);
        return 1;
    }

    int msqid = atoi(argv[1]);
    struct msqid_ds ds;

    // Get current info
    if (msgctl(msqid, IPC_STAT, &ds) == -1) {
        perror("msgctl IPC_STAT");
        return 1;
    }

    printf("Old mode: %o\n", ds.msg_perm.mode & 0777);

    // Change permission
    ds.msg_perm.mode = strtol(argv[2], NULL, 8);

    if (msgctl(msqid, IPC_SET, &ds) == -1) {
        perror("msgctl IPC_SET");
        return 1;
    }

    // Verify
    msgctl(msqid, IPC_STAT, &ds);
    printf("New mode: %o\n", ds.msg_perm.mode & 0777);

    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp28$ gcc chgperm.c -o chgperm
ruturajwairkar@RuturajW:~/handson2/Exp28$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages
0x41077760 0          ruturajwai 666        0            0
0x0b180079 1          ruturajwai 644        0            0
0x000004d2 2          ruturajwai 666        100          1
0x41077782 3          ruturajwai 666        0            0

ruturajwairkar@RuturajW:~/handson2/Exp28$ ./chgperm 2 0644
Old mode: 666
New mode: 644
*/
