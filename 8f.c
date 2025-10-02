/*
========================================================================================================================================================================================
Name : 8f.c
Author : Keyur Sanjaykumar Padiya
Description : 8f. Write a separate program using signal system call to catch SIGVTALRM (use setitimer system call)

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGVTALRM (setitimer)\n");
}

int main() {
    signal(SIGVTALRM, handler);
    struct itimerval timer;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_VIRTUAL, &timer, NULL);
    while(1); // Consume CPU to trigger virtual timer
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8f.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGVTALRM (setitimer)
*/