/*
========================================================================================================================================================================================
Name : 9.c
Author : Keyur Sanjaykumar Padiya
Description : 9. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - Use signal system call.

Date : 20th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main() {
    printf("PID: %d\n", getpid());

    // Ignore SIGINT
    signal(SIGINT, SIG_IGN);
    printf("SIGINT is ignored for 7 seconds.press Ctrl+C...\n");
    sleep(7);

    // Reset SIGINT to default action
    signal(SIGINT, SIG_DFL);
    printf("SIGINT is now reset to default. Press Ctrl+C to terminate...\n");

    // Wait to allow user to test
    while (1) {
        sleep(1);
    }

    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 9.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
PID: 101769
SIGINT is ignored for 7 seconds.press Ctrl+C...
^CSIGINT is now reset to default. Press Ctrl+C to terminate...
^C
*/
