/*
========================================================================================================================================================================================
Name : 32d.c
Author : Keyur Sanjaykumar Padiya
Description : 32d. Write a program to implement semaphore to protect any critical section.
              d. remove the created semaphore

Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    key_t key = ftok("ticket.c", 'T');  // use same key
    int semid = semget(key, 1, 0666);
    semctl(semid, 0, IPC_RMID);
    printf("Semaphore removed.\n");
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/New Folder/MT2025065$ gcc -o out6 32d.c
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out3
Current ticket: 100
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out4
Enter data: 102
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out5
Process 111223 trying to access resource...
Process 111223 got resource!
Process 111223 released resource.
iiitb@KeY:~/Desktop/New Folder/MT2025065$ ./out6
Semaphore removed.
*/