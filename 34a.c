/*
========================================================================================================================================================================================
Name : 34.c
Author : Keyur Sanjaykumar Padiya
Description : 34. Write a program to create a concurrent server.
              a. use fork
              
Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main(){
  int server_fd, client_fd;
  struct sockaddr_in addr;
  char buffer[1024];

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);

  bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
  listen(server_fd, 5);

  printf("Server listening...\n");

  while(1){
    client_fd = accept(server_fd, NULL, NULL);

    pid_t pid = fork();
    if(pid == 0){          // child process
      close(server_fd);
      int n = read(client_fd, buffer, sizeof(buffer));
      buffer[n] = '\0';
      printf("Child PID %d says: %s\n", getpid(), buffer);
      write(client_fd, "OK", 2);
      close(client_fd);
      exit(0);
    }
    close(client_fd);
  }
  return 0;           // parent closes client socket
}
/*
 Output:
Server:-
iiitb@KeY:~/Desktop/New Folder/MT2025065$ gcc -o out2 34a.c
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out2
Server listening...
Child PID 113854 says: hey

Child PID 113876 says: how are you
Client:-
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Server waiting for clients...
Hey
iiitb@KeY:~/Desktop/Hands-on_List2$ nc localhost 8080
how are you
*/