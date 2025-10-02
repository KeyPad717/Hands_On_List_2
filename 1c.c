/*
========================================================================================================================================================================================
Name : 1c.c      
Author : Keyur Sanjaykumar Padiya
Description : 1c. Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second using ITIMER_PROF.
              
Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>=
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_PROF expired: signal %d\n", sig);
}

int main() {
    struct itimerval timer;

    signal(SIGPROF, handler);

    // Interval: 10 microseconds
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;

    // Initial expiration: 10 seconds of CPU time (user + system)
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    printf("Waiting for ITIMER_PROF...\n");
    setitimer(ITIMER_PROF, &timer, NULL);

    while (1) {
        // Consume CPU
        for (volatile long i = 0; i < 100000000; i++);
    }

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Waiting for ITIMER_PROF...
ITIMER_PROF expired: signal 27
*/