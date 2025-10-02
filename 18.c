/*
========================================================================================================================================================================================
Name : 18.c
Author : Keyur Sanjaykumar Padiya
Description : 18. Write a program to find out total number of directories on the pwd.
              execute ls -l | grep ^d | wc ? Use only dup2.

Date : 12th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid1, pid2;
    pipe(pipe1); // Between ls and grep
    pipe(pipe2); // Between grep and wc
    // -------- First child: runs `ls -l` --------
    if ((pid1 = fork()) == 0) {
        dup2(pipe1[1], STDOUT_FILENO);   // stdout → pipe1 write
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }
    // -------- Second child: runs `grep ^d` --------
    if ((pid2 = fork()) == 0) {
        dup2(pipe1[0], STDIN_FILENO);    // stdin  ← pipe1 read
        dup2(pipe2[1], STDOUT_FILENO);   // stdout → pipe2 write
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep");
        exit(1);
    }
    // -------- Parent: runs `wc` --------
    dup2(pipe2[0], STDIN_FILENO);        // stdin ← pipe2 read
    close(pipe1[0]); close(pipe1[1]);
    close(pipe2[0]); close(pipe2[1]);
    execlp("wc", "wc", NULL);
    perror("execlp wc");
    return 0;
}
/*
 Output: 
// JUST FOR CHECKING, I CREATED A NEW DIRECTORY NAMED "test_dir" AND IT HAS NO FILES IN IT //
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 18.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
      1       9      53
*/
