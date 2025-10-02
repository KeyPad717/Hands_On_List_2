/*
========================================================================================================================================================================================
Name : 10c.c
Author : Keyur Sanjaykumar Padiya
Description : 10c. Write a separate program using sigaction system call to catch SIGFPE

Date : 20th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGFPE: Arithmetic exception (divide by zero)!\n");
    exit(1);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGFPE, &sa, NULL);

    printf("Triggering SIGFPE (divide by zero)...\n");
    int x = 1 / 0;  // Intentional divide by zero
    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out2
Triggering SIGFPE (divide by zero)...
Caught SIGFPE: Arithmetic exception (divide by zero)!
*/
