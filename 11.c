/*
========================================================================================================================================================================================
Name : 11.c
Author : Keyur Sanjaykumar Padiya
Description : 11. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal use sigaction system call.

Date : 21th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

int main() {
    struct sigaction sa_ignore, sa_default;

    // Ignore SIGINT
    memset(&sa_ignore, 0, sizeof(sa_ignore));
    sa_ignore.sa_handler = SIG_IGN;
    sigaction(SIGINT, &sa_ignore, NULL);

    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(7);

    // Reset default action for SIGINT
    memset(&sa_default, 0, sizeof(sa_default));
    sa_default.sa_handler = SIG_DFL;
    sigaction(SIGINT, &sa_default, NULL);

    printf("SIGINT restored to default. Try pressing Ctrl+C again...\n");
    sleep(7);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 11.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
SIGINT is now ignored. Try pressing Ctrl+C...
^CSIGINT restored to default. Try pressing Ctrl+C again...
^C
*/
