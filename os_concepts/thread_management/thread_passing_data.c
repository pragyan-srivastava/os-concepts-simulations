/*
 * File: thread_passing_data.c
 * Author: PS
 * Date: 2026-04-01
 * Description: Demonstrates the correct way to pass arguments to pthreads,
 *              addressing the common error of passing the address of a loop variable.
 *              Uses malloc to ensure each thread receives its own copy of the argument.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int global_arr[10] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};

void *choosePrime(void *arg) {
  //   sleep(1);
  int index = *(int *)arg;
  printf("\nThread %d: %d\n", index + 1, global_arr[index]);
  free(arg);
  return 0;
}

int main() {
  pthread_t threadArr[10];
  for (int i = 0; i < 10; i++) {
    // UNPREDICTABLE OUTPUT
    // The address of loop variable `i` is passed to all threads, so
    // every thread
    // receives a pointer to the SAME memory location. Since the main thread
    // keeps modifying `i`, worker threads may read its value after the loop has
    // advanced (often i == 10), leading to incorrect indices or out-of-bounds
    // access.

    // Each thread must receive its own independent copy of the
    // argument. This can be done by allocating memory (malloc) for each index
    // or using a separate array of indices, ensuring no shared mutable variable
    // is passed.

    // SO,
    int *arg = malloc(sizeof(int));
    *arg = i;

    if (pthread_create(&threadArr[i], NULL, &choosePrime, arg) != 0) {

      perror("Thread Creation Failed");
      return 1;
    }
  }

  for (int i = 0; i < 10; i++) {

    if (pthread_join(threadArr[i], NULL) != 0) {
      perror("Thread Join Failed\n");
      return 1;
    }
  }

  return 0;
}