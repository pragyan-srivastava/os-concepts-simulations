/*
 * File: 1-fork.c
 * Author: PS
 * Date: 2026-03-10
 * Description: Basic example demonstrating the fork() system call,
 *              showing how parent and child processes receive different return values.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {

  int id = fork();
  // Makes the clone of this process at this point of line (state) with PC,
  // Register, Other values as it is and start execution parallely of child,
  // parent process kernel decides exactly in what order and both processes get
  // executed and when, how many context switches happen to have this info
  // fork() returns 0 to child process and pid of child to parent process
  if (id == -1) {

    printf("Process Creation failed\n");
    return EXIT_FAILURE;
  }
  printf("hello world from id: %d\n", id);
  if (id == 0) {
    printf("This will be only executed by child process...%d\n", getpid());
  } else {
    printf("This will be only executed by parent process...%d\n", id);
  }

  return 0;
}