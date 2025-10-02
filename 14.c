/*
========================================================================================================================================================================================
Name : 14.c
Author : Keyur Sanjaykumar Padiya
Description : 14. Write a simple program to create a pipe, write to the pipe, read from pipe and display on the monitor.

Date : 11th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];    
    pipe(fd);
    char write_message[] = "Hello! this is Pipe";
    char read_message[40];
    write(fd[1], write_message, strlen(write_message) + 1);
    read(fd[0], read_message, sizeof(read_message));
    printf("Message received from pipe: %s\n", read_message);
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 14.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Message received from pipe: Hello! this is Pipe
*/
