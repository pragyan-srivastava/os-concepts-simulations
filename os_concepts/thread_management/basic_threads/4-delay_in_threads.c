/*
 * File: 4-delay_in_threads.c
 * Author: PS
 * Date: 2026-04-03
 * Description: Demonstrates concurrent execution of multiple pthreads using sleep()
 *              to highlight parallel execution and the independent nature of threads.
 */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *threadRoutine(void *args) {
  int *id = (int *)args;
  printf("hello world from Thread %d\n", *id);
  sleep(3);
  printf("Thread %d Routine Ends.\n",
         *id); // Shows true concurrent execution of threads
  return 0;
}

int main() {
  pthread_t t1, t2;
  int id1 = 1;
  int id2 = 2;
  if (pthread_create(&t1, NULL, threadRoutine, &id1) != 0) {
    perror("Thread Creation Failed\n");
    return 1;
  }
  if (pthread_create(&t2, NULL, threadRoutine, &id2) != 0) {
    perror("Thread Creation Failed\n");
    return 1;
  }
  pthread_join(t1, NULL);
  pthread_join(t2, NULL);
  return 0;
}
