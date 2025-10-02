/*
========================================================================================================================================================================================
Name : 13a.c
Author : Keyur Sanjaykumar Padiya
Description : 13a. Write two programs: first program is waiting to catch SIGSTOP signal, the second program will send the signal (using kill system call). 
              Find out whetherthe first program is able to catch the signal or not.
            
Date : 21th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d\n", sig);
}

int main() {
    printf("PID of this process: %d\n", getpid());

    // Attempt to catch SIGSTOP
    signal(SIGSTOP, handler);

    printf("Waiting for SIGSTOP...\n");

    // Infinite loop to keep the process running
    while(1) {
        sleep(1);
    }

    return 0;
}
/*
 Output:
Terminal 1:-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 13a.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
PID of this process: 103738
Waiting for SIGSTOP...

[4]+  Stopped                 ./out1

Terminal 2:-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out3 13b.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out3 103738
Sending SIGSTOP to process 103738
*/
