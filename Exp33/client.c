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
    int sockfd;
    struct sockaddr_in addr;
    char msg[100] = "Hello from client";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, "SERVER_IP_HERE", &addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&addr, sizeof(addr));

    write(sockfd, msg, strlen(msg));
    read(sockfd, msg, sizeof(msg));
    printf("Server says: %s\n", msg);

    close(sockfd);
    return 0;
}

/*
Output:

ruturajwairkar@RuturajW:~/handson2/Exp33$ ./client
Server says: Hello from client
*/
