/*
 * File: pipe.c
 * Author: PS
 * Date: 2026-04-01
 * Description: Implementation of bi-directional Inter-Process Communication (IPC)
 *              between a parent and child process using two pipes.
 *              Processes continuously exchange messages.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MSG_SIZE 100

int main() {
    int pipe1[2];  // Parent → Child
    int pipe2[2];  // Child → Parent

    char parent_msg[MSG_SIZE];
    char child_msg[MSG_SIZE];

    pipe(pipe1);
    pipe(pipe2);

    int pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    // ------------------ CHILD PROCESS ------------------
    else if (pid == 0) {
        close(pipe1[1]);  // close write end of pipe1
        close(pipe2[0]);  // close read end of pipe2

        while (1) {
            // Read from parent
            read(pipe1[0], parent_msg, MSG_SIZE);
            printf("[Child PID %d] Received: %s\n", getpid(), parent_msg);

            // Prepare response
            printf("[Child PID %d] Enter message: ", getpid());
            fgets(child_msg, MSG_SIZE, stdin);
            child_msg[strcspn(child_msg, "\n")] = '\0';

            // Send to parent
            write(pipe2[1], child_msg, strlen(child_msg) + 1);
        }
    }

    // ------------------ PARENT PROCESS ------------------
    else {
        close(pipe1[0]);  // close read end of pipe1
        close(pipe2[1]);  // close write end of pipe2

        while (1) {
            // Parent input
            printf("[Parent PID %d] Enter message: ", getpid());
            fgets(parent_msg, MSG_SIZE, stdin);
            parent_msg[strcspn(parent_msg, "\n")] = '\0';

            // Send to child
            write(pipe1[1], parent_msg, strlen(parent_msg) + 1);

            // Read response
            read(pipe2[0], child_msg, MSG_SIZE);
            printf("[Parent PID %d] Received: %s\n", getpid(), child_msg);
        }
    }

    return 0;
}