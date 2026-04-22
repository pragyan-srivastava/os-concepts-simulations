/*
 * File: 1-creating_thread.c
 * Author: PS
 * Date: 2026-03-11
 * Description: Basic example demonstrating the creation and joining of a single
 *              pthread, illustrating fundamental multi-threading concepts.
 */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *threadRoutine() {
  printf("hello world\n");
  return 0;
}

int main() {
  pthread_t t1;
  pthread_create(
      &t1, NULL, &threadRoutine,
      NULL); // creates a thread to run the function routine and terminate
  // First parameter is thread structure pointer, atribute, function that thread
  // will execute, argument to be passed on to function
  pthread_join(t1, NULL); // pthread_join(thread_struct, exit return value);
  return 0;
}
