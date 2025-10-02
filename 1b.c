/*
========================================================================================================================================================================================
Name : 1b.c      
Author : Keyur Sanjaykumar Padiya
Description : 1b. Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second using ITIMER_VIRTUAL.
              
Date : 16th sept, 2025
========================================================================================================================================================================================
*/
// itimer_virtual.c
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
void handler(int sig) {
    printf("ITIMER_VIRTUAL expired: signal %d\n", sig);
}
int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    // Interval: 10 microseconds
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;

    // Initial expiration: 10 seconds of CPU time
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);
    printf("Waiting for ITIMER_VIRTUAL...\n");
    while (1) {
        // Consume CPU to trigger timer
        
        for (volatile long i = 0; i < 100000000; i++);
    }

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Waiting for ITIMER_VIRTUAL...
ITIMER_VIRTUAL expired: signal 26
*/