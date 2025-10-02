/*
========================================================================================================================================================================================
Name : 17b.c
Author : Keyur Sanjaykumar Padiya
Description : 17(b). Program to execute "ls -l | wc" using dup2.
Date : 12th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // ---------------- CHILD PROCESS: "ls -l" ----------------
        close(fd[0]);              // child won't read
        close(1);                  // close STDOUT (fd = 1)
        dup2(fd[1],STDOUT_FILENO);                // duplicate write-end → lowest free fd (which is 1)
        close(fd[1]);              // not needed anymore
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    } 
    else {
        // ---------------- PARENT PROCESS: "wc" ----------------
        close(fd[1]);              // parent won't write
        close(0);                  // close STDIN (fd = 0)
        dup2(fd[0],STDIN_FILENO);                // duplicate read-end → lowest free fd (which is 0)
        close(fd[0]);              // not needed anymore
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 17a.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
     40     353    1916
*/