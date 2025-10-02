/*
========================================================================================================================================================================================
Name : 24.c
Author : Keyur Sanjaykumar Padiya
Description : 24. Write a program to create a message queue and print the key and message queue id.

Date : 29th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msgid;

    // Generate a unique key for the message queue
    key = ftok("msgqueue", 65);  // 'msgqueuefile' can be any existing file
    printf("Generated Key: %d\n", key);

    // Create the message queue with read/write permissions for owner, group, others
    msgid = msgget(key, 0666 | IPC_CREAT);
    printf("Message Queue ID: %d\n", msgid);

    return 0;
}


/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ touch msgqueue
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 24.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Generated Key: 1090856508
Message Queue ID: 1
*/