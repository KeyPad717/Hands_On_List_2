/*
========================================================================================================================================================================================
Name : 6.c
Author : Keyur Sanjaykumar Padiya
Description : 6. Write a simple program to create three threads.

Date : 16th sept, 2025
========================================================================================================================================================================================
*/

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Thread function: executed by each thread
void* thread_function(void* arg) {
    int id = *(int*)arg;           // Get thread ID passed as argument
    printf("Thread %d is running\n", id);
    return NULL;                   // Thread exits
}

int main() {
    pthread_t threads[3];          // Array to store thread identifiers
    int thread_ids[3] = {1, 2, 3}; // Unique IDs for each thread

    // Create 3 threads
    for (int i = 0; i < 3; i++) {
        // pthread_create: creates a new thread
        // &threads[i] → store thread ID
        // NULL → default attributes
        // thread_function → function the thread executes
        // &thread_ids[i] → argument passed to thread function
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    // Wait for all threads to finish execution
    for (int i = 0; i < 3; i++) {
        // pthread_join: blocks main thread until threads[i] finishes
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished execution.\n");

    return 0;
}
/*
 Output:
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 6.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Thread 1 is running
Thread 3 is running
Thread 2 is running
All threads have finished execution.
*/

