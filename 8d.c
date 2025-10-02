/*
========================================================================================================================================================================================
Name : 8d.c
Author : Keyur Sanjaykumar Padiya
Description : 8d. Write a separate program using signal system call to catch SIGALRM (use alarm system call).

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGALRM (alarm)\n");
}

int main() {
    signal(SIGALRM, handler);
    alarm(3); // 3 seconds
    pause();
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8d.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGALRM (alarm)
*/