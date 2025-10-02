/*
========================================================================================================================================================================================
Name : 19.c
Author : Keyur Sanjaykumar Padiya
Description : 19. Create a FIFO file by
a. mknod command
b. mkfifo command
c. use strace command to find out, which command (mknod or mkfifo) is better.
c. mknod system call
d. mkfifo library function

Date : 25th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
	system("mknod fifo_a p");
	printf("FIFO created using mknod command (fifo_a)\n");

	system("mkfifo fifo_b");
	printf("FIFO created using mkfifo command (fifo_b)\n");

	system("strace -c mkfifo fifo_c");
	printf("c.mkfifo internally calls mknod\n");

	mknod("fifo_d", S_IFIFO | 0666, 0);
	mkfifo("fifo_e", 0666);

	return 0;
}
/*OUTPUT
iiitb@KeY:~/Desktop/Hands-on_List2$ ls -l
total 25
-rw-rw-r-- 1 iiitb iiitb  1596 Sep 25 19:40 19.c
-rwxrwxr-x 1 iiitb iiitb 16088 Sep 25 19:41 out1
prw-rw-r-- 1 iiitb iiitb     0 Sep 25 19:41 fifo_a
prw-rw-r-- 1 iiitb iiitb     0 Sep 25 19:41 fifo_b
prw-rw-r-- 1 iiitb iiitb     0 Sep 25 19:41 fifo_c
prw-rw-r-- 1 iiitb iiitb     0 Sep 25 19:41 fifo_d
prw-rw-r-- 1 iiitb iiitb     0 Sep 25 19:41 fifo_e
*/