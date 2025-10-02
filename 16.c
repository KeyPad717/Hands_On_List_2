/*
========================================================================================================================================================================================
Name : 16.c
Author : Keyur Sanjaykumar Padiya
Description : 16. Write a program to send and receive data from parent to child vice versa. Use two way communication.

Date : 11th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main() {
    int fd1[2], fd2[2];   // Two pipes
    pipe(fd1); // for Parent → Child
    pipe(fd2); // for Child → Parent
    pid_t pid;
    char parent_msg[] = "Hey kiddo, this is Parent!";
    char child_msg[]  = "Hello, child here!";
    char buffer[100];
    pid = fork();
    if (pid > 0) {
        // ================= PARENT PROCESS =================

        // Write message to child
        write(fd1[1], parent_msg, strlen(parent_msg) + 1);

        // Read message from child
        read(fd2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(fd1[1]);
        close(fd2[0]);

    } else {
        // ================= CHILD PROCESS =================
        close(fd1[1]); // child won’t write into Pipe1
        close(fd2[0]); // child won’t read from Pipe2


        // Read message from parent
        read(fd1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // Write reply to parent
        write(fd2[1], child_msg, strlen(child_msg) + 1);

        close(fd1[0]);
        close(fd2[1]);
    }

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 16.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Child received: Hey kiddo, this is Parent!
Parent received: Hello, child here!
*/
