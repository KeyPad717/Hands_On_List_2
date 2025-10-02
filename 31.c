/*
========================================================================================================================================================================================
Name : 31.c
Author : Keyur Sanjaykumar Padiya
Description : 31. Write a program to create a semaphore and initialize value to the semaphore.
              a. create a binary semaphore
              b. create a counting semaphore

Date : 1st oct, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    key_t key;
    int semid;

    // Generate a unique key
    key = ftok("testfile", 65);  // "semfile" can be any existing file

    // ======= Binary Semaphore =======
    semid = semget(key, 1, 0666 | IPC_CREAT);  // 1 semaphore
    semctl(semid, 0, SETVAL, 1);               // Initialize to 1
    printf("Binary semaphore created with id %d and initial value 1\n", semid);

    // ======= Counting Semaphore =======
    semid = semget(key + 1, 3, 0666 | IPC_CREAT);  // 3 semaphores
    semctl(semid, 0, SETVAL, 5);                   // Initialize first to 5
    semctl(semid, 1, SETVAL, 10);                  // Second to 10
    semctl(semid, 2, SETVAL, 15);                  // Third to 15
    printf("Counting semaphore created with id %d\n", semid);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 31.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Binary semaphore created with id 0 and initial value 1
Counting semaphore created with id 1
*/