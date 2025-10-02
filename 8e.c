/*
========================================================================================================================================================================================
Name : 8e.c
Author : Keyur Sanjaykumar Padiya
Description : 8e. Write a separate program using signal system call to catch SIGALRM (use setitimer system call)

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGALRM (setitimer)\n");
}

int main() {
    signal(SIGALRM, handler);
    struct itimerval timer;
    timer.it_value.tv_sec = 2;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);
    pause();
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8e.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGALRM (setitimer)
*/