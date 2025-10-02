/*
========================================================================================================================================================================================
Name : 27.c
Author : Keyur Sanjaykumar Padiya
Description : 27. Write a program to receive messages from the message queue.
              a. with 0 as a flag
              b. with IPC_NOWAIT as a flag

Date : 30th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key = ftok("msgqueue.txt", 65);  // Generate a unique key
    int msgid = msgget(key, 0666 | IPC_CREAT); // Create/get message queue

    struct msg_buffer message;

    // --------- Blocking receive (flag = 0) ---------
    msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0);
    printf("Blocking receive: Message received: %s\n", message.msg_text);

    // --------- Non-blocking receive (flag = IPC_NOWAIT) ---------
    if (msgrcv(msgid, &message, sizeof(message.msg_text), 1, IPC_NOWAIT) != -1)
        printf("Non-blocking receive: Message received: %s\n", message.msg_text);
    else
        printf("Non-blocking receive: No message available\n");

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 27.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Blocking receive: Message received: Hello from sender!
Non-blocking receive: No message available
*/