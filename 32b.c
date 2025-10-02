/*
========================================================================================================================================================================================
Name : 32b.c
Author : Keyur Sanjaykumar Padiya
Description : 32b. Write a program to implement semaphore to protect any critical section.
              b. protect shared memory from concurrent write access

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
    key_t key = ftok("shmfile", 'S');

    // Create shared memory
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    // Create semaphore
    int semid = semget(key, 1, 0666 | IPC_CREAT);
    union semun u; 
    u.val = 1;
    semctl(semid, 0, SETVAL, u);

    // Attach shared memory
    char *str = (char*) shmat(shmid, NULL, 0);

    struct sembuf p = {0, -1, 0}, v = {0, 1, 0};

    // Enter critical section
    semop(semid, &p, 1);

    printf("Enter data: ");
    fgets(str, 1024, stdin);  // Read into shared memory

    // Exit critical section
    semop(semid, &v, 1);

    // Detach shared memory
    shmdt(str);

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