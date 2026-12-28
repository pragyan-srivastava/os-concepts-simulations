/*
 * File: 1A.c
 * Author: PS
 * Date: 2026-03-17
 * Description: Demonstrates parent and child processes using fork() and wait().
 *              One child performs arithmetic, another reads from files.
 */

#include <fcntl.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>



int main() {
    int n1, n2;
    printf("Enter two numbers:");
    scanf("%d %d", &n1, &n2);
    pid_t pid1, pid2;
    pid1 = fork();
    if (pid1 < 0) {
        perror("Failed 1st Child Creation");
        exit(1);
    } else if (pid1 == 0) {
        // CHILD PROCESS 1
        printf("[Child 1]: Sum: %d + %d = %d\n", n1, n2, n1 + n2);
        exit(0);
    } else {
        // PARENT PROCESS
        pid2 = fork();
        if (pid2 < 0) {
            perror("Failed 2nd Child Creation");
            exit(1);
        } else if (pid2 == 0) {
            // CHILD PROCESS 2
            int fd1 = open("file1.txt", O_RDONLY);
            int fd2 = open("file2.txt", O_RDONLY);
            if (fd1 == -1 || fd2 == -1) {
                perror("[Child 2]: Could Not open the file.\n");
                exit(1);
            }
            char buffer[100];
            int bytesRead;
            printf("\n\n[Child 2]: File 1 - ");
            while ((bytesRead = read(fd1, buffer, sizeof(buffer) - 1)) > 0) {
                buffer[bytesRead] = '\0';
                printf("%s", buffer);
            }
            printf("\n");

            memset(buffer, 0, sizeof(buffer));
            printf("\n\n[Child 2]: File 2 - ");
            while ((bytesRead = read(fd2, buffer, sizeof(buffer) - 1)) > 0) {
                buffer[bytesRead] = '\0';
                printf("%s", buffer);
            }
            printf("\n[Child 2] Reading Complete closing both the files.\n");
            close(fd1);
            close(fd2);
            exit(0);
        } else {
            // PARENT PROCESS CONTINUED
            // wait(NULL) stops the parent until a child process finishes.
            // We call it twice because we have two children.

            wait(NULL);
            wait(NULL);
            printf("\n\n[Parent]: All children finished");
            printf("\n[Parent]: Sum: %d + %d = %d", n1, n2, n1 + n2);
            printf("\n[Parent]: Exiting...\n");
            exit(0);
        }
    }
    return 0;
}