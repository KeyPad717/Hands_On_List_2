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

    // Create two FIFOs for bidirectional communication
    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    // Open FIFO1 for writing (send message to other process)
    int fd1 = open(FIFO1, O_WRONLY);
    printf("Enter message for Process 2: ");
    fgets(write_msg, sizeof(write_msg), stdin);
    write(fd1, write_msg, strlen(write_msg) + 1);
    close(fd1);

    // Open FIFO2 for reading (receive reply from other process)
    int fd2 = open(FIFO2, O_RDONLY);
    read(fd2, read_msg, sizeof(read_msg));
    printf("Process 1 received: %s\n", read_msg);
    close(fd2);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out3 21_writer_reader.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out3
Enter message for Process 2: hey there Process 1 here!
Process 1 received: oh hey, i received your message - Process 2
*/