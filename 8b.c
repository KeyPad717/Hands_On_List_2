/*
========================================================================================================================================================================================
Name : 8b.c
Author : Keyur Sanjaykumar Padiya
Description : 8b. Write a separate program using signal system call to catch SIGINT.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGINT: Ctrl+C pressed\n");
}

int main() {
    signal(SIGINT, handler);
    while(1) {
        printf("Running... Press Ctrl+C\n");
        sleep(2);
    }
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8b.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Running... Press Ctrl+C
Running... Press Ctrl+C
^CCaught SIGINT: Ctrl+C pressed
*/
