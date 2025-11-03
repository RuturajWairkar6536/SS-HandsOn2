/*
Name : 34
Author : Ruturaj Wairkar
Description : 34. Write a program to create a concurrent server.
a. use fork
b. use pthread_create
Date: 10th September 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUF 1024

void* client_thread(void* arg) {
    int c = *(int*)arg; free(arg);
    char buf[BUF]; int n;
    printf("Thread started in process (PID %d)\n", getpid());
    while ((n = read(c, buf, BUF)) > 0) {
        buf[n] = '\0';
        printf("[PID %d] Client says: %s\n", getpid(), buf);
        write(c, buf, n);  // Echo back
    }
    printf("[PID %d] Client disconnected.\n", getpid());
    close(c);
    return NULL;
}

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(PORT), INADDR_ANY};
    bind(s, (struct sockaddr*)&addr, sizeof(addr));
    listen(s, 5);
    printf("Server (PID %d) listening on port %d...\n", getpid(), PORT);

    while (1) {
        int* c = malloc(sizeof(int));
        *c = accept(s, NULL, NULL);

        if (fork() == 0) {  // child process
            close(s);
            pthread_t t;
            pthread_create(&t, NULL, client_thread, c);
            pthread_detach(t);
            pause(); // keep child alive while thread works
            exit(0);
        } else {
            close(*c); // parent closes copy
            free(c);
        }
    }
}

/*
Output:

Terminal 1:
ruturajwairkar@RuturajW:~/handson2/Exp34$ gcc fork_server.c -o fork_server
ruturajwairkar@RuturajW:~/handson2/Exp34$ ./fork_server
Server (PID 5567) listening on port 8080...
Thread started in process (PID 5576)
[PID 5576] Client says: hello

Terminal 2:
ruturajwairkar@RuturajW:~/handson2/Exp34$ telnet 127.0.0.1 8080
Trying 127.0.0.1...
Connected to 127.0.0.1.
Escape character is '^]'.
hello
hello

*/
