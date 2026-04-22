/*
 * File: mutex_intro.c
 * Author: PS
 * Date: 2026-04-01
 * Description: Demonstrates the correct use of a pthread mutex for
 *              synchronization, protecting a shared global counter from
 *              race conditions when accessed by multiple threads.
 */

#include <pthread.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

long long global_counter = 0;
pthread_mutex_t mutex;
void *routine() {
  for (int i = 0; i < 200000; i++) {
    pthread_mutex_lock(&mutex);
    global_counter++;
    pthread_mutex_unlock(&mutex);
  }

  return 0;
}

int main() {

  pthread_t t1, t2;
  pthread_mutex_init(&mutex, NULL);
  if (pthread_create(&t1, NULL, routine, NULL) != 0) {
    perror("Thread1 Creation Failed\n");
    return 1;
  }
  if (pthread_create(&t2, NULL, routine, NULL) != 0) {
    perror("Thread2 Creation Failed\n");
    return 1;
  }
  // Main thread would have to wait for both the threads to finish before
  // showing final output
  pthread_join(t1, NULL);
  pthread_join(t2, NULL);

  printf("\nVALUE OF COUNTER IS: %lld\n\n",
         global_counter); // STILL INCORRECT FOR MULTIPLE RUNs
  pthread_mutex_destroy(&mutex);
  return 0;
}