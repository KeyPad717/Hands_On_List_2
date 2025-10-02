/*
========================================================================================================================================================================================
Name : 5.c
Author : Keyur Sanjaykumar Padiya
Description : 5. Write a program to print the system limitation of
              a. maximum length of the arguments to the exec family of functions.
              b. maximum number of simultaneous process per user id.
              c. number of clock ticks (jiffy) per second.
              d. maximum number of open files
              e. size of a page
              f. total number of pages in the physical memory
              g. number of currently available pages in the physical memory.
              
Date : 16th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>

int main() {
    // Maximum size of arguments/env passed to exec() in bytes
    long arg_max = sysconf(_SC_ARG_MAX);
    printf("Maximum length of arguments to exec family: %ld bytes\n", arg_max);

    // Number of processes a single user can have at once
    long child_max = sysconf(_SC_CHILD_MAX);
    printf("Maximum number of simultaneous processes per user ID: %ld\n", child_max);

    // Number of clock ticks per second (used in CPU time calculations)
    long clk_tck = sysconf(_SC_CLK_TCK);
    printf("Number of clock ticks (jiffy) per second: %ld\n", clk_tck);

    // Max files a process can open at once
    long open_max = sysconf(_SC_OPEN_MAX);
    printf("Maximum number of open files: %ld\n", open_max);

    // Memory page size in bytes
    long page_size = sysconf(_SC_PAGESIZE);
    printf("Size of a memory page: %ld bytes\n", page_size);

    // Total number of physical memory pages
    long phys_pages = sysconf(_SC_PHYS_PAGES);
    printf("Total number of physical memory pages: %ld\n", phys_pages);

    // Currently available pages in physical memory
    long avphys_pages = sysconf(_SC_AVPHYS_PAGES);
    printf("Currently available physical memory pages: %ld\n", avphys_pages);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 5.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Maximum length of arguments to exec family: 2097152 bytes
Maximum number of simultaneous processes per user ID: 30303
Number of clock ticks (jiffy) per second: 100
Maximum number of open files: 1048576
Size of a memory page: 4096 bytes
Total number of physical memory pages: 1977635
Currently available physical memory pages: 229392
*/