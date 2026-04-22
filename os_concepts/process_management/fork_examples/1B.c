/*
 * File: 1B.c
 * Author: PS
 * Date: 2026-04-01
 * Description: Demonstrates the creation of processes in a ladder-hierarchy
 *              using multiple fork() calls and wait() to ensure parent waits for child.
 */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
int main() {
  int levels;
  printf("Enter Number of levels in Ladder:");
  scanf("%d", &levels);
  pid_t pid;
  printf("\nLadder Hierarchy Construction:\n");
  for (int i = 1; i <= levels; i++) {
    pid = fork();
    if (pid < 0) {
      perror("\nFork failed.\n");
      exit(1);
    }
    if (pid == 0) {
      // This is Child Process of i th Parent
      printf("\nLevel %d: PID: %d, Parent PID: %d\n", i, getpid(), getppid());
      //   if (i == levels) {
      //     printf("\nLOADING code of 1st part to be executed...\n\n");
      //     char *path = "./1A";
      //     execl(path, "1A", NULL);

      //     // --- CRITICAL POINT ---
      //     // If execl() is successful, the lines below will NEVER execute.
      //     // If they do execute, it means the replacement failed.

      //     perror("execl failed");
      //     exit(1);
      //   }
    } else {
      // This is the parent process
      // printf("\nParent Waiting. PID: %d,Parent PID: %d\n", getpid(),
      // getppid());
      wait(NULL); // Force parent to wait for its immediate child
      exit(0); // Once child is done, parent exits to prevent ladder duplication
    }
  }
  return 0;
}
