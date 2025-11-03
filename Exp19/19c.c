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

ruturajwairkar@RuturajW:~/handson2/Exp19ND$ strace -o log1.txt mknod myfifo3 p
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ strace -o log2.txt mkfifo myfifo4
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ grep mknod log1.txt
execve("/usr/bin/mknod", ["mknod", "myfifo3", "p"], 0x7fff1ef08b30  48 vars ) = 0
mknodat(AT_FDCWD, "myfifo3", S_IFIFO|0666) = 0
ruturajwairkar@RuturajW:~/handson2/Exp19ND$ grep mknod log2.txt
mknodat(AT_FDCWD, "myfifo4", S_IFIFO|0666) = 0
*/
