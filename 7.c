/*
========================================================================================================================================================================================
Name : 7.c
Author : Keyur Sanjaykumar Padiya
Description : 7. Write a simple program to print the created thread ids.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Thread function: prints its own thread ID
void* print_tid(void* arg) {
    pthread_t tid = pthread_self();  // Get calling thread's ID
    printf("Thread ID: %lu\n", (unsigned long)tid);
    return NULL;
}

int main() {
    pthread_t t1, t2, t3; // Declare 3 thread identifiers

    // Create 3 threads
    pthread_create(&t1, NULL, print_tid, NULL);
    pthread_create(&t2, NULL, print_tid, NULL);
    pthread_create(&t3, NULL, print_tid, NULL);

    // Wait for all threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 7.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Thread ID: 136416396830400
Thread ID: 136416405223104
Thread ID: 136416388437696
*/
