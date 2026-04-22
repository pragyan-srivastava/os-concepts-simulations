/*
 * File: wait_fork.c
 * Author: PS
 * Date: 2026-03-28
 * Description: Demonstrates the use of the wait() system call, where a parent process
 *              pauses its execution until a child process terminates. Explains
 *              how to capture and interpret the child's exit status.
 */

#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {

  int id = fork();
  int n = 0;
  if (id == 0) {
    n = 1;
  } else {
    n = 6;
    int status;
    wait(&status);
    // This wait function holds and the parent's process execution
    // until the child process completes and terminates, so both
    // the process are kind of synchronous now, wait(&status), here
    // status is the pointer where the wait would return the exit status for
    // child process completion, we can call wait(NULL) if we dont want to
    // capture status code
    /*
    1. WIFEXITED(status)
        True if the child exited normally.

    2. WEXITSTATUS(status)
        Gives the exit code (0–255).

    3. WIFSIGNALED(status)
        True if the child was killed by a signal.

    4. WTERMSIG(status)
        Which signal killed it.
    */
    // printf("\nChild Completed with status code: %d\n",status);
  }
  for (int i = n; i < n + 5; i++) {
    printf(" %d", i);
    fflush(stdout);
    sleep(1);
  }
  if (id != 0) {
    printf("\n");
  }
  return 0;
}