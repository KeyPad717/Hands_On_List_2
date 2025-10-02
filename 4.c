/*
========================================================================================================================================================================================
Name : 4.c
Author : Keyur Sanjaykumar Padiya
Description : 4. Write a program to measure how much time is taken to execute 100 getppid ( ) system call. Use time stamp counter.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// Function to read CPU timestamp counter
static __inline__ uint64_t rdtsc() {
    unsigned int lo, hi;
    __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}
int main() {
    uint64_t start, end;
    int i;

    // Read timestamp before loop
    start = rdtsc();

    for (i = 0; i < 100; i++) {
        getppid();   // call 100 times
    }

    // Read timestamp after loop
    end = rdtsc();

    printf("CPU cycles taken for 100 getppid() calls: %llu\n", (unsigned long long)(end - start));
    printf("Average cycles per call: %llu\n", (unsigned long long)(end - start) / 100);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
CPU cycles taken for 100 getppid() calls: 98977
Average cycles per call: 989
*/