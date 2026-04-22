/*
 * File: 5-async-fork.c
 * Author: PS
 * Date: 2026-04-10
 * Description: Demonstrates asynchronous execution of parent and child processes
 *              after a fork() call, highlighting non-deterministic scheduling
 *              using sleep() and fflush(stdout).
 */

#include <stdio.h>
#include <unistd.h>

int main() {

  int id = fork();
  int n = 0;
  if (id == 0) {
    n = 1;
  } else {
    n = 6;
  }
  for (int i = n; i < n + 5; i++) {
    printf(" %d", i);
    fflush(stdout);
    // This is used to instantly flush the buffer and force every time
    // printf is called, output must be printed as other all processes maintain
    // their stdout buffer seperateky and once done they syscall write in chunk
    // so even if process might have context switched we wont see random order
    // inside a process
    sleep(1);
    // This is essential to see randomness using context switches as loop 5
    // times is very small computation process requires microsecinds so if we
    // dont put intentional delay mordern proccessors would switch process
    // by then loop completes
  }
  printf("\n");
  return 0;
}