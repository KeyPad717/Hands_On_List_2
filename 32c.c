/*
========================================================================================================================================================================================
Name : 32c.c
Author : Keyur Sanjaykumar Padiya
Description : 32c. Write a program to implement semaphore to protect any critical section.
              c. protect multiple pseudo resources ( may be two) using counting semaphore

Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

union semun { int val; };

int main() {
    key_t key = ftok("multi", 'M');
    int semid = semget(key, 1, 0666 | IPC_CREAT);

    // 2 resources available
    union semun u; u.val = 2;  
    semctl(semid, 0, SETVAL, u);

    struct sembuf p = {0, -1, 0}, v = {0, 1, 0};

    printf("Process %d trying to access resource...\n", getpid());
    semop(semid, &p, 1);
    printf("Process %d got resource!\n", getpid());

    sleep(5); // simulate usage

    semop(semid, &v, 1);
    printf("Process %d released resource.\n", getpid());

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