/*
========================================================================================================================================================================================
Name : 1a.c      
Author : Keyur Sanjaykumar Padiya
Description : 1a. Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second using ITIMER_REAL
              
Date : 16th sept, 2025
========================================================================================================================================================================================
*/
// itimer_real.c
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Timer expired: signal %d\n", sig);
}

int main() {
    struct itimerval timer;

    signal(SIGALRM, handler);

    // Interval for repeated expiration (10 microseconds)
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 0;

    // Initial expiration (10 seconds)
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    while (1) {
        printf("Waiting for ITIMER_REAL...\n");
        pause(); // Wait for signal
    }

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Waiting for ITIMER_REAL...
Timer expired: signal 14
*/