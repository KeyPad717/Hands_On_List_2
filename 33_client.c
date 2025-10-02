/*
========================================================================================================================================================================================
Name : 33.c
Author : Keyur Sanjaykumar Padiya
Description : 33. Write a program to communicate between two machines using socket.

Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "Hello there! this is client";
    char buffer[1024] = {0};

    // 1. Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // 2. Convert IP and connect to server
    inet_pton(AF_INET, "SERVER_IP_HERE", &serv_addr.sin_addr);
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // 3. Send message to server
    send(sock, message, strlen(message), 0);
    printf("Message sent to server\n");

    // 4. Read server response
    read(sock, buffer, sizeof(buffer));
    printf("Server's message: %s\n", buffer);

    close(sock);

    return 0;
}
/*
 Output:
Terminal 1 (server's side):-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 33_server.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Server waiting for connection...
Client's message: Hello there! this is client
Message sent to client!

Terminal 2 (client's side):-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out3 33_client.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out3
Message sent to server
Server's message: Hello! this is server
*/