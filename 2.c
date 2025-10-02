/*
========================================================================================================================================================================================
Name : 2.c
Author : Keyur Sanjaykumar Padiya
Description : 2. Write a program to print the system resource limits. Use getrlimit system call.
Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/resource.h>
#include <limits.h>

int main() {
    struct rlimit rl;

    // RLIMIT_CPU → CPU time in seconds
    if (getrlimit(RLIMIT_CPU, &rl) == 0)
        printf("CPU time limit: soft = %ld, hard = %ld seconds\n", rl.rlim_cur, rl.rlim_max);

    // RLIMIT_FSIZE → Maximum file size
    if (getrlimit(RLIMIT_FSIZE, &rl) == 0)
        printf("File size limit: soft = %ld, hard = %ld bytes\n", rl.rlim_cur, rl.rlim_max);

    // RLIMIT_DATA → Maximum data segment size
    if (getrlimit(RLIMIT_DATA, &rl) == 0)
        printf("Data segment limit: soft = %ld, hard = %ld bytes\n", rl.rlim_cur, rl.rlim_max);

    // RLIMIT_STACK → Maximum stack size
    if (getrlimit(RLIMIT_STACK, &rl) == 0)
        printf("Stack size limit: soft = %ld, hard = %ld bytes\n", rl.rlim_cur, rl.rlim_max);

    // RLIMIT_NOFILE → Maximum number of open files
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0)
        printf("Max open files: soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);

    return 0;
}
/*
Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
CPU time limit: soft = -1, hard = -1 seconds
File size limit: soft = -1, hard = -1 bytes
Data segment limit: soft = -1, hard = -1 bytes
Stack size limit: soft = 8388608, hard = -1 bytes
Max open files: soft = 1048576, hard = 1048576
*/