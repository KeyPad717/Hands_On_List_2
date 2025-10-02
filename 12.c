/*
========================================================================================================================================================================================
Name : 12.c
Author : Keyur Sanjaykumar Padiya
Description : 12. Write a program to create an orphan process. Use kill system call to send SIGKILL signal to the parent process from the child process.

Date : 21th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>

int main() {
    pid_t pid;

    pid = fork(); // Create a child process

    if (pid > 0) {
        // ================= PARENT PROCESS =================
        printf("Parent PID: %d\n", getpid());
        sleep(5); // Give child time to kill parent
        printf("Parent alive (this won't print if child kills parent)\n");
    } 
    else if (pid == 0) {
        // ================= CHILD PROCESS =================
        printf("Child PID: %d, Parent PID before killing: %d\n", getpid(), getppid());
        kill(getppid(), SIGKILL); // Send SIGKILL to parent
        sleep(1);
        printf("Child PID: %d, Parent PID after killing: %d\n", getpid(), getppid()); // Should show 1 (init) if parent is killed
    } 
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 12.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Parent PID: 11002
Child PID: 11003, Parent PID before killing: 11002
Killed
iiitb@KeY:~/Desktop/Hands-on_List2$ Child PID: 11003, Parent PID after killing: 3442
*/