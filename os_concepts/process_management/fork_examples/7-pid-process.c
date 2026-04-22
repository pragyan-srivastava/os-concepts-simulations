/*
 * File: 7-pid-process.c
 * Author: PS
 * Date: 2026-04-05
 * Description: Demonstrates the use of getpid() and getppid() system calls
 *              to retrieve the process ID and parent process ID after a fork() call.
 */

#include <stdio.h>
#include <unistd.h>
int main() {
  int id = fork();
  printf("Process ID: %d\n", getpid());
  if (id != 0)
    sleep(1);
  printf("Current Process ID: %d, Parent Process ID: %d\n", getpid(),
         getppid());

  return 0;
}