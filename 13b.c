/*
========================================================================================================================================================================================
Name : 13b.c
Author : Keyur Sanjaykumar Padiya
Description : 13b. Write two programs: first program is waiting to catch SIGSTOP signal, the second program will send the signal (using kill system call). 
              Find out whetherthe first program is able to catch the signal or not.
            
Date : 21th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage: %s <PID>\n", argv[0]);
        return 1;
    }

    int pid = atoi(argv[1]);
    printf("Sending SIGSTOP to process %d\n", pid);

    kill(pid, SIGSTOP);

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
