/*
========================================================================================================================================================================================
Name : 10a.c
Author : Keyur Sanjaykumar Padiya
Description : 10a. Write a separate program using sigaction system call to catch SIGSEGV.

Date : 20th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGSEGV\nSegmentation fault detected!\n");
    exit(1);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGSEGV, &sa, NULL);

    printf("Raising SIGSEGV...\n");
    int *ptr = NULL;
    *ptr = 42;  // Intentional segmentation fault
    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 10a.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Raising SIGSEGV...
Caught SIGSEGV
Segmentation fault detected!
*/
