/*
========================================================================================================================================================================================
Name : 30.c
Author : Keyur Sanjaykumar Padiya
Description : 30. Write a program to create a shared memory.
              a. write some data to the shared memory
              b. attach with O_RDONLY and check whether you are able to overwrite.
              c. detach the shared memory
              d. remove the shared memory

Date : 30th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <stdlib.h>

int main() {
    key_t key = ftok("testfile", 65);  // generate unique key
    int shmid;
    char *str;

    // Create shared memory segment of size 1024 bytes
    shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    // Attach to shared memory with default read/write
    str = (char*) shmat(shmid, NULL, 0);

    // Write data
    strcpy(str, "Hello from shared memory!");
    printf("Data written to the shared memory: %s\n", str);

    // Detach
    shmdt(str);

    // Attach in read-only mode
    str = (char*) shmat(shmid, NULL, SHM_RDONLY);
    printf("Data read from the shared memory: %s\n", str);

    // Attempt to overwrite (will cause segmentation fault if uncommented)
    // strcpy(str, "Trying to overwrite");  

    // Detach
    shmdt(str);

    // Remove shared memory
    shmctl(shmid, IPC_RMID, NULL);
    printf("Shared memory removed successfully.\n");

    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ touch testfile
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 30.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Data written to the shared memory: Hello from shared memory!
Data read from the shared memory: Hello from shared memory!
Shared memory removed successfully.
*/