/*
========================================================================================================================================================================================
Name : 22.c
Author : Keyur Sanjaykumar Padiya
Description : 22. Write a program to wait for data to be written into FIFO within 10 seconds, use select system call with FIFO.

Date : 28th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/stat.h>

int main() {
    const char *fifo = "myfifo";

    // Create FIFO if not already present
    mkfifo(fifo, 0666);

    // Open FIFO for reading
    int fd = open(fifo, O_RDONLY | O_NONBLOCK);

    fd_set readfds;
    struct timeval timeout;

    // Set timeout → 10 seconds
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;

    // Initialize fd set
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    printf("Waiting for data on FIFO for 10 seconds...\n");

    // select() monitors file descriptors
    int ret = select(fd + 1, &readfds, NULL, NULL, &timeout);

    if (ret == 0) {
        printf("Timeout! waited for 10 seconds but there was no data written.\n");
    } 
    else {
        if (FD_ISSET(fd, &readfds)) {
            char buffer[100];
            int n = read(fd, buffer, sizeof(buffer));
            if (n > 0) {
                buffer[n] = '\0';
                printf("Data received: %s\n", buffer);
            }
        }
    }

    close(fd);
    return 0;
}
/*
 Output:
Terminal 1:-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 22.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Waiting for data on FIFO for 10 seconds...
Data received: hello

Terminal 2:-
iiitb@KeY:~/Desktop/Hands-on_List2$ echo "hello">myfifo
*/
