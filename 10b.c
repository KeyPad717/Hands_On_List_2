/*
========================================================================================================================================================================================
Name : 10b.c
Author : Keyur Sanjaykumar Padiya
Description : 10b. Write a separate program using sigaction system call to catch SIGINT

Date : 20th sept, 2025
========================================================================================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>

void func(int sig, siginfo_t *si, void *unused){
	printf("  `CAUGHT SIGFPE : signal is %d....\n", sig);
	fflush(stdout);
}

int main(){
	struct sigaction s;

	s.sa_flags = SA_SIGINFO;
	s.sa_sigaction = func;
	sigemptyset(&s.sa_mask);


	sigaction(SIGINT,&s, NULL);

	printf("RUNNING.. CTRL+C to send SIGINT .... \n");

	while(1) pause();
	return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/New Folder/MT2025065$ gcc -o out2 10b.c
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out2
RUNNING.. CTRL+C to send SIGINT .... 
^C  `CAUGHT SIGFPE : signal is 2....
*/
