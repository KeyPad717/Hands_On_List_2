/*
========================================================================================================================================================================================
Name : 20.c
Author : Keyur Sanjaykumar Padiya
Description : 20. Write two programs so that both can communicate by FIFO -Use one way communication.

Date : 28th sept, 2025
========================================================================================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    const char *fifo_path = "/tmp/myfifo";
    char message[] = "Hello from Writer process!";

    // Create FIFO file if it does not exist
    mkfifo(fifo_path, 0666);

    // Open FIFO for writing
    int fd = open(fifo_path, O_WRONLY);

    // Write message into FIFO
    write(fd, message, strlen(message) + 1);
    printf("Writer: Message sent: %s\n", message);

    close(fd);
    return 0;
}
/*
 Output:
Terminal 1 :-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out3 20_writer.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out3
Writer: Message sent: Hello from Writer process!

Terminal 2 :-
iiitb@KeY:~/Desktop/Hands-on_List2$ gcc -o out1 20_reader.c
iiitb@KeY:~/Desktop/Hands-on_List2$ ./out1
Reader: Message received: Hello from Writer process!
*/