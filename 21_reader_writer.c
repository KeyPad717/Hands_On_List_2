/*
========================================================================================================================================================================================
Name : 21.c
Author : Keyur Sanjaykumar Padiya
Description : 21. Write two programs so that both can communicate by FIFO -Use two way communications.

Date : 28th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"

int main() {
    char write_msg[100], read_msg[100];

    // Open FIFO1 for reading (receive message from process 1)
    int fd1 = open(FIFO1, O_RDONLY);
    read(fd1, read_msg, sizeof(read_msg));
    printf("Process 2 received: %s\n", read_msg);
    close(fd1);

    // Open FIFO2 for writing (send reply back)
    int fd2 = open(FIFO2, O_WRONLY);
    printf("Enter reply for Process 1: ");
    fgets(write_msg, sizeof(write_msg), stdin);
    write(fd2, write_msg, strlen(write_msg) + 1);
    close(fd2);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 21_reader_writer.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Process 2 received: hey there Process 1 here!
Enter reply for Process 1: oh hey, i received your message - Process 2
*/