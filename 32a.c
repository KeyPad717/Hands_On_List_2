/*
========================================================================================================================================================================================
Name : 32a.c
Author : Keyur Sanjaykumar Padiya
Description : 32a. Write a program to implement semaphore to protect any critical section.
              a. rewrite the ticket number creation program using semaphore

Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>

union semun { int val; };

int main() {
    key_t key = ftok("ticket.c", 'T');
    int shmid = shmget(key, sizeof(int), 0666 | IPC_CREAT);
    int semid = semget(key, 1, 0666 | IPC_CREAT);

    // init semaphore
    union semun u; u.val = 1;
    semctl(semid, 0, SETVAL, u);

    int *ticket = shmat(shmid, NULL, 0);
    if (*ticket == 0) *ticket = 100;  // starting ticket

    struct sembuf p = {0, -1, 0}, v = {0, 1, 0};

    // critical section
    semop(semid, &p, 1);  
    printf("Current ticket: %d\n", (*ticket)++);
    semop(semid, &v, 1);

    shmdt(ticket);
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