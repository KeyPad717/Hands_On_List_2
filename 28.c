/*
========================================================================================================================================================================================
Name : 28.c
Author : Keyur Sanjaykumar Padiya
Description : 28. Write a program to change the exiting message queue permission. (use msqid_ds structure)
Date : 30th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msgid;
    struct msqid_ds buf;

    // Generate a unique key
    key = ftok("msgqueuefile", 65);

    // Get message queue id
    msgid = msgget(key, 0666);

    // Get current message queue info
    msgctl(msgid, IPC_STAT, &buf);

    // Change access permissions to 0644
    buf.msg_perm.mode = 0644;

    // Set updated permissions
    msgctl(msgid, IPC_SET, &buf);

    printf("Message queue permissions updated to 0644.\n");
    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 28.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Message queue permissions updated to 0644.
*/