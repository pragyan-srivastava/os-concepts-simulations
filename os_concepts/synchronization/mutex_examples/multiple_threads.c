/*
 * File: multiple_threads.c
 * Author: PS
 * Date: 2026-03-12
 * Description: Demonstrates a race condition with multiple threads incrementing
 *              a shared counter, and its resolution using a pthread mutex
 *              for thread synchronization.
 */

#include <pthread.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#define N_THREADS 3
pthread_mutex_t mutex;
long long counter;

void *routine() {
  int local_var = 0;
  for (int i = 0; i < 100000; i++) {
    local_var++;
  }
  pthread_mutex_lock(&mutex);
  counter += local_var;
  pthread_mutex_unlock(&mutex);

  return 0;
}

int main() {
  pthread_t threadArr[N_THREADS];
  pthread_mutex_init(&mutex, NULL);

  for (int i = 0; i < N_THREADS; i++) {
    if (pthread_create(&threadArr[i], NULL, routine, NULL) != 0) {
      perror("Thread Creation Failed...\n");
      return 1;
    }
    printf("Thread %d Has been created.\n", i);
  }
  for (int i = 0; i < N_THREADS; i++) {
    // join in seperate lloop so that true interleaving could take place
    pthread_join(threadArr[i], NULL);
    printf("Thread %d has completed its execution.\n", i);
  }
  printf("\nValue of COUNTER: %lld\n\n", counter);

  pthread_mutex_destroy(&mutex);
}