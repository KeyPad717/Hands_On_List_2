/*
========================================================================================================================================================================================
Name : 3.c
Author : Keyur Sanjaykumar Padiya
Description : 3. Write a program to set (any one) system resource limit. Use setrlimit system call.
Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include<stdio.h>
#include<sys/resource.h>
#include<unistd.h>
#include <stdio.h>
#include <sys/resource.h>
#include <stdlib.h>

int main() {
    struct rlimit limit;

    limit.rlim_cur = 512 * 512;   // 512KB soft limit
    limit.rlim_max = 1024 * 1024;   // 1 MB hard limit
    setrlimit(RLIMIT_FSIZE, &limit);

    // Get updated limits
    getrlimit(RLIMIT_FSIZE, &limit);

    printf("Updated Soft limit: %lu, Hard limit: %lu\n",
           (unsigned long)limit.rlim_cur,
           (unsigned long)limit.rlim_max);

    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 3.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Updated Soft limit: 262144, Hard limit: 1048576
*/
