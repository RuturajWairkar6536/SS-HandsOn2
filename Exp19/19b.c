/*
Name : 18
Author : Ruturaj Wairkar
Description : 
Date: 10th September 202519. Create a FIFO file by
a. mknod command
b. mkfifo command
c. use strace command to find out, which command (mknod or mkfifo) is better.
c. mknod system call
d. mkfifo library function
============================================================================
*/

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp19ND$ mkfifo myfifo2
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ ls -l
total 4
-rw-rw-r-- 1 ruturajwairkar ruturajwairkar 197 Oct  1 22:48 19a.c
prw-rw-r-- 1 ruturajwairkar ruturajwairkar   0 Oct  1 22:46 myfifo
prw-rw-r-- 1 ruturajwairkar ruturajwairkar   0 Oct  1 22:49 myfifo2
*/
