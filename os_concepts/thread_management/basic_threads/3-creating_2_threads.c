/*
 * File: 3-creating_2_threads.c
 * Author: PS
 * Date: 2026-03-13
 * Description: Basic example demonstrating the creation and joining of two pthreads,
 *              also illustrating how to pass arguments to thread routines.
 */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *threadRoutine(void *args) {
  int *id = (int *)args;
  printf("hello world from Thread %d\n", *id);
  return 0;
}

int main() {
  pthread_t t1, t2;
  int id1 = 1;
  int id2 = 2;
  pthread_create(&t1, NULL, threadRoutine, &id1);
  pthread_create(&t2, NULL, threadRoutine, &id2);
  pthread_join(t1, NULL);
  pthread_join(t2, NULL);
  return 0;
}
