/*
 * File: fifo_writer.c
 * Author: PS
 * Date: 2026-04-10
 * Description: Demonstrates writing to a named pipe (FIFO) for Inter-Process Communication (IPC).
 *              This process creates the FIFO, waits for a reader to connect, and then
 *              sends messages typed by the user. It unlinks the FIFO upon exit.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h> // For mkfifo
#include <string.h>
#include <errno.h>    // For errno and EEXIST
#include <sys/types.h> // For mkfifo

#define FIFO_NAME "myfifo"
#define MAX_BUF 1024

int main() {
    int fd;
    char buf[MAX_BUF];

    /* create the FIFO (named pipe) */
    // mkfifo creates a FIFO special file with the given pathname and permissions.
    // It returns 0 on success, -1 on error.
    // If the FIFO already exists, it does nothing and returns 0, unless an error occurs.
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        // Check if error is due to FIFO already existing
        if (errno != EEXIST) {
            perror("FIFO Writer: Failed to create FIFO");
            exit(EXIT_FAILURE);
        }
    }

    printf("FIFO Writer: Waiting for readers...\n");
    // Open the FIFO for writing. This call will block until a reader opens it for reading.
    fd = open(FIFO_NAME, O_WRONLY); 
    if (fd == -1) {
        perror("FIFO Writer: Failed to open FIFO for writing");
        exit(EXIT_FAILURE);
    }
    printf("FIFO Writer: Reader connected. Type messages to send, or 'exit' to quit.\n");

    while (1) {
        printf("> ");
        if (fgets(buf, MAX_BUF, stdin) == NULL) {
            // Handle EOF or error
            break; 
        }
        buf[strcspn(buf, "\n")] = 0; // Remove newline character

        if (strcmp(buf, "exit") == 0) {
            printf("FIFO Writer: Exiting.\n");
            break;
        }

        // Write message to FIFO. strlen(buf) + 1 to include the null terminator.
        if (write(fd, buf, strlen(buf) + 1) == -1) {
            perror("FIFO Writer: Failed to write to FIFO");
            exit(EXIT_FAILURE);
        }
    }

    close(fd);
    unlink(FIFO_NAME); // Delete the FIFO file from the filesystem
    return 0;
}
