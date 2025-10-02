/*
========================================================================================================================================================================================
Name : 29.c
Author : Keyur Sanjaykumar Padiya
Description : 29. Write a program to remove the message queue.

Date : 30th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key = ftok("progfile", 65);  // Generate a unique key
    int msgid = msgget(key, 0666 | IPC_CREAT); // Get the message queue

    // Remove the message queue
    msgctl(msgid, IPC_RMID, NULL);

    printf("Message queue removed successfully.\n");
    return 0;
}

/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 29.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Message queue removed successfully.
*/