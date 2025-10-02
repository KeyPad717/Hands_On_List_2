/*
========================================================================================================================================================================================
Name : 25.c
Author : Keyur Sanjaykumar Padiya
Description : 25. Write a program to print a message queue's (use msqid_ds and ipc_perm structures)
              a. access permission
              b. uid, gid
              c. time of last message sent and received
              d. time of last change in the message queue
              e. size of the queue
              f. number of messages in the queue
              g. maximum number of bytes allowed
              h. pid of the msgsnd and msgrcv

Date : 29th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

int main() {
    key_t key;
    int msqid;
    struct msqid_ds buf;

    // Generate key (ensure file exists)
    key = ftok("msgfile.txt", 65);

    // Create/access message queue
    msqid = msgget(key, 0666 | IPC_CREAT);

    // Get message queue info
    msgctl(msqid, IPC_STAT, &buf);

    printf("Message Queue ID: %d\n", msqid);

    // Access permissions
    printf("Access Permissions: %o\n", buf.msg_perm.mode & 0777);
    printf("Owner UID: %d, Owner GID: %d\n", buf.msg_perm.uid, buf.msg_perm.gid);
    printf("Last message sent time: %s", ctime(&buf.msg_stime));
    printf("Last message received time: %s", ctime(&buf.msg_rtime));
    printf("Last change time: %s", ctime(&buf.msg_ctime));
    printf("Current bytes in queue: %ld\n", buf.__msg_cbytes);  // Linux-specific
    printf("Number of messages in queue: %ld\n", buf.msg_qnum);
    printf("Max bytes allowed in queue: %ld\n", buf.msg_qbytes);
    printf("PID of last msgsnd: %d\n", buf.msg_lspid);
    printf("PID of last msgrcv: %d\n", buf.msg_lrpid);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ touch msgfile.txt
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 25.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Message Queue ID: 2
Access Permissions: 666
Owner UID: 1000, Owner GID: 1000
Last message sent time: Thu Jan  1 05:30:00 1970
Last message received time: Thu Jan  1 05:30:00 1970
Last change time: Wed Oct  1 13:08:44 2025
Current bytes in queue: 0
Number of messages in queue: 0
Max bytes allowed in queue: 16384
PID of last msgsnd: 0
PID of last msgrcv: 0
*/