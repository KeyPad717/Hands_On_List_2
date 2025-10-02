/*
========================================================================================================================================================================================
Name : 26.c
Author : Keyur Sanjaykumar Padiya
Description : 26. Write a program to send messages to the message queue. Check $ipcs -q

Date : 30th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct msg_buffer {
    long msg_type;       // Message type
    char msg_text[100];  // Message content
};

int main() {
    key_t key = ftok("msgqueuefile", 65);   // Generate unique key
    int msgid = msgget(key, 0666 | IPC_CREAT);  // Create message queue

    struct msg_buffer message;
    message.msg_type = 1;  // Set message type
    strcpy(message.msg_text, "Hello from sender!");

    // Send message
    msgsnd(msgid, &message, sizeof(message.msg_text), 0);

    printf("Message sent: %s\n", message.msg_text);
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 26.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Message sent: Hello from sender!
iiitb@KeY:~/Desktop/Hands-on_List2$ ipcs -q

------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0xffffffff 0          iiitb      666        100          1           
0x4105263c 1          iiitb      666        0            0           
0x41052ddc 2          iiitb      666        0            0
*/