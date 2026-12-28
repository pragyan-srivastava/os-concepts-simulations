/*
 * File: fifo_reader.c
 * Author: PS
 * Date: 2026-04-10
 * Description: Demonstrates reading from a named pipe (FIFO) for Inter-Process Communication (IPC).
 *              This process opens the FIFO for reading, waits for a writer to connect,
 *              and then prints messages received from the writer.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h> // For mkfifo (though writer typically creates)
#include <string.h>
#include <errno.h> // For errno and EEXIST
#include <sys/types.h> // For mkfifo

#define FIFO_NAME "myfifo"
#define MAX_BUF 1024

int main() {
    int fd;
    char buf[MAX_BUF];

    /* create the FIFO (named pipe) if it doesn't exist already (writer might create it) */
    // It's good practice for both sides to attempt mkfifo, or just the server.
    // If mkfifo returns -1 and errno is EEXIST, it means it already exists, which is fine.
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        if (errno != EEXIST) {
            perror("FIFO Reader: Failed to create FIFO");
            exit(EXIT_FAILURE);
        }
    }

    printf("FIFO Reader: Waiting for writer...\n");
    // Open the FIFO for reading. This call will block until a writer opens it for writing.
    fd = open(FIFO_NAME, O_RDONLY); 
    if (fd == -1) {
        perror("FIFO Reader: Failed to open FIFO for reading");
        exit(EXIT_FAILURE);
    }
    printf("FIFO Reader: Writer connected. Reading messages...\n");

    while (1) {
        ssize_t bytes_read = read(fd, buf, MAX_BUF); // Read message from FIFO
        if (bytes_read == -1) {
            perror("FIFO Reader: Failed to read from FIFO");
            exit(EXIT_FAILURE);
        } else if (bytes_read == 0) {
            printf("FIFO Reader: Writer closed pipe. Exiting.\n");
            break; // Writer closed the pipe
        } else {
            // FIFO reads can split a message or contain several NUL-delimited messages.
            static int at_start = 1;
            for (ssize_t i = 0; i < bytes_read; i++) {
                if (at_start) printf("Received: ");
                at_start = buf[i] == '\0';
                putchar(at_start ? '\n' : buf[i]);
            }
        }
    }

    close(fd);
    // The writer process is typically responsible for unlinking the FIFO.
    // If the reader unlinks it while the writer is still using it, it can cause issues.
    return 0;
}
