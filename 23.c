/*
========================================================================================================================================================================================
Name : 23.c
Author : Keyur Sanjaykumar Padiya
Description : 23. Write a program to print the maximum number of files can be opened within a process and size of a pipe (circular buffer).

Date : 28th sept, 2025
========================================================================================================================================================================================
*/
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <fcntl.h>

int main() {
    // Maximum number of files a process can open
    long max_files = sysconf(_SC_OPEN_MAX);
    printf("Maximum number of files a process can open: %ld\n", max_files);

    // Pipe buffer size
    int fd[2];
    pipe(fd);
    int pipe_size = fcntl(fd[0], F_GETPIPE_SZ);
    printf("Size of a pipe (circular buffer): %d bytes\n", pipe_size);

    close(fd[0]);
    close(fd[1]);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 23.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Maximum number of files a process can open: 1048576
Size of a pipe (circular buffer): 65536 bytes
*/