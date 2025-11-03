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

void* client(void* arg) {
    int c = *(int*)arg; free(arg);
    char buf[BUF]; int n;
    printf("Client connected!\n");
    while ((n = read(c, buf, BUF)) > 0) {
        buf[n] = '\0';
        printf("Client says: %s\n", buf);
        write(c, buf, n);
    }
    printf("Client disconnected.\n");
    close(c); return NULL;
}

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {AF_INET, htons(PORT), INADDR_ANY};
    bind(s, (struct sockaddr*)&addr, sizeof(addr));
    listen(s, 5);
    printf("Server listening on port %d...\n", PORT);

    while (1) {
        int* c = malloc(sizeof(int));
        *c = accept(s, NULL, NULL);
        pthread_t t; pthread_create(&t, NULL, client, c);
        pthread_detach(t);
    }
}

/*
Output:

Terminal 1:
ruturajwairkar@RuturajW:~/handson2/Exp34ND$ gcc pthread_server.c -o pthread_server
ruturajwairkar@RuturajW:~/handson2/Exp34ND$ ./pthread_server
Server listening on port 8080...
Client connected!
Client says: hello

Client says: how are you ?

Terminal 2:
ruturajwairkar@RuturajW:~/handson2/Exp34ND$ telnet 127.0.0.1 8080
Trying 127.0.0.1...
Connected to 127.0.0.1.
Escape character is '^]'.
hello
hello
how are you ?
how are you ?
*/
