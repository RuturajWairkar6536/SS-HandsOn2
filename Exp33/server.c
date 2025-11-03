/*
Name : 33
Author : Ruturaj Wairkar
Description : 33. Write a program to communicate between two machines using socket.
Date: 10th September 2025
============================================================================
*/


#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsock;
    struct sockaddr_in addr;
    char msg[100] = "Hello from server";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(sockfd, (struct sockaddr*)&addr, sizeof(addr));
    listen(sockfd, 1);
    newsock = accept(sockfd, NULL, NULL);

    read(newsock, msg, sizeof(msg));
    printf("Client says: %s\n", msg);
    write(newsock, msg, strlen(msg));

    close(newsock);
    close(sockfd);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp33$ gcc client.c -o client
ruturajwairkar@RuturajW:~/handson2/Exp33$ ./server
Client says: Hello from client
*/
