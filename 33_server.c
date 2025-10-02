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
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    char *message = "Hello! this is server";

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Bind socket to IP and PORT
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on any local IP
    address.sin_port = htons(PORT);
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    // 3. Listen for incoming connections
    listen(server_fd, 3);

    printf("Server waiting for connection...\n");

    // 4. Accept connection
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);

    // 5. Read message from client
    read(new_socket, buffer, sizeof(buffer));
    printf("Client's message: %s\n", buffer);

    // 6. Send reply to client
    send(new_socket, message, strlen(message), 0);
    printf("Message sent to client!\n");

    close(new_socket);
    close(server_fd);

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