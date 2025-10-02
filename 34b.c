/*
========================================================================================================================================================================================
Name : 34.c
Author : Keyur Sanjaykumar Padiya
Description : 34. Write a program to create a concurrent server.
              b. use pthread_create
              
Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

void* handle(void* arg) {
    int client_fd = (int)arg;
    free(arg);

    char buffer[1024];
    int n = read(client_fd, buffer, sizeof(buffer));
    buffer[n] = '\0';

    pthread_t tid = pthread_self();
    printf("Thread ID %lu says: %s\n", tid, buffer);

    write(client_fd, "OK", 2);
    close(client_fd);
    return NULL;
}

int main() {
    int server_fd;
    struct sockaddr_in addr;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    printf("Server listening...\n");

    while (1) {
        int* client_fd = malloc(sizeof(int));
        *client_fd = accept(server_fd, NULL, NULL);

        pthread_t tid;
        pthread_create(&tid, NULL, handle, client_fd);
        pthread_detach(tid);
    }

    return 0;
}
/* Output:-
 iiitb@KeY:~/Desktop/New Folder/MT2025065$ nc localhost 8080
 hey there
 OK 
 iiitb@KeY:~/Desktop/New Folder/MT2025065$ nc localhost 8080
 how are you
 OK
 iiitb@KeY:~/Desktop/New Folder/MT2025065$ gcc -o out2 34b.c
 iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out2
 Server listening...
 Thread ID 131217143887552 says: hey there
 Thread ID 131217143887552 says: how are you
*/