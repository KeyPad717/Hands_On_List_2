/*
========================================================================================================================================================================================
Name : 17c.c
Author : Keyur Sanjaykumar Padiya
Description : 17(c). Program to execute "ls -l | wc" using fcntl.
Date : 12th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // ---------------- CHILD PROCESS: "ls -l" ----------------
        close(fd[0]);                  
        close(STDOUT_FILENO);                 
        fcntl(fd[1], F_DUPFD, STDOUT_FILENO);   // duplicate fd[1] into fd=1
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    } 
    else {
        // ---------------- PARENT PROCESS: "wc" ----------------
        close(fd[1]);                  
        close(STDIN_FILENO);                 
        fcntl(fd[0], F_DUPFD, STDIN_FILENO);   // duplicate fd[0] into fd=0
        close(fd[0]);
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