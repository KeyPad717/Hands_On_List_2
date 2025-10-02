/*
========================================================================================================================================================================================
Name : 15.c
Author : Keyur Sanjaykumar Padiya
Description : 15. Write a simple program to send some data from parent to the child process.

Date : 11th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main() {
    int fd[2];     
    pipe(fd);                 
    pid_t pid;
    char write_message[] = "hey kiddo!";
    char read_message[100];
    pid = fork();
    if (pid > 0) {  
        close(fd[0]); 
        write(fd[1], write_message, strlen(write_message) + 1);
        printf("Parent is sending message to the child!!!\n");
        close(fd[1]);  
    } 
    else if (pid == 0) {  
        close(fd[1]);  
        read(fd[0], read_message, sizeof(read_message));
        printf("Child received this message from Parent: %s\n", read_message);
        close(fd[0]); 
    }
    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 15.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Parent is sending message to the child!!!
Child received this message from Parent: hey kiddo!
*/
