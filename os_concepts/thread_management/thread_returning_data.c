/*
 * File: thread_returning_data.c
 * Author: PS
 * Date: 2026-04-01
 * Description: Demonstrates the correct method for returning data from pthreads
 *              by allocating memory on the heap using malloc, and explaining
 *              the dangers of returning pointers to stack variables.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DICES 5

void *rolldice() {
  int local = (rand() % 6) + 1;

  // returning &local would be wrong:
  // local is a stack variable → destroyed after function returns
  // pointer becomes dangling → undefined behavior (segfault)

  int *val = malloc(sizeof(int));
  if (!val) {
    perror("malloc failed");
    pthread_exit(NULL);
  }

  // returning heap memory is safe
  // persists after thread exits and can be collected via pthread_join
  *val = local;
  //   printf("\n[THREAD] POINTER VALUE RETURNED: %p\n", val);

  return val;
}

int main() {
  pthread_t threadArr[DICES];

  srand(time(NULL));

  for (int i = 0; i < DICES; i++) {
    if (pthread_create(&threadArr[i], NULL, rolldice, NULL) != 0) {
      perror("Thread Creation Failed");
      return 1;
    }
    printf("Thread %d created\n", i);
  }

  for (int i = 0; i < DICES; i++) {
    int *res;

    if (pthread_join(threadArr[i], (void **)&res) != 0) {
      perror("Thread Join Failed\n");
      return 1;
    }

    // printf("\n[MAIN] POINTER RECEIVED: %p\n", res);
    printf("DICE %d: %d\n", i + 1, *res);

    free(res);
  }

  return 0;
}