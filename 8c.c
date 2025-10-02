/*
========================================================================================================================================================================================
Name : 8c.c
Author : Keyur Sanjaykumar Padiya
Description : 8c. Write a separate program using signal system call to catch SIGFPE.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include<unistd.h>
void handler(int sig) {
    printf("Caught SIGFPE\nFloating Point Exception\n");
    _exit(1);
}

int main() {
    signal(SIGFPE, handler);
    int a = 1, b = 0;
    int c = a / b; // Division by zero
    printf("%d\n", c);
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8c.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGFPE
Floating Point Exception
*/