/*
========================================================================================================================================================================================
Name : 8g.c
Author : Keyur Sanjaykumar Padiya
Description : 8g. Write a separate program using signal system call to catch SIGPROF (use setitimer system call)

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGPROF (setitimer)\n");
}

int main() {
    signal(SIGPROF, handler);
    struct itimerval timer;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_PROF, &timer, NULL);
    while(1); // Busy loop to consume CPU
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 8g.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Caught SIGPROF (setitimer)
*/