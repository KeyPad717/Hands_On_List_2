/*
========================================================================================================================================================================================
Name : 8a.c
Author : Keyur Sanjaykumar Padiya
Description : 8a. Write a separate program using signal system call to catch SIGSEGV.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>   
void handler(int sig) {
    printf("Caught SIGSEGV\nSegmentation Fault\n");
    _exit(1);
}

int main() {
    signal(SIGSEGV, handler);
    int *ptr = NULL;
    *ptr = 42; // Will cause SIGSEGV
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8a.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGSEGV
Segmentation Fault
*/