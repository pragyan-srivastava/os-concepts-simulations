/*
 * File: manual_lock.c
 * Author: PS
 * Date: 2026-04-08
 * Description: Demonstrates an *incorrect* attempt at thread synchronization
 *              using a simple boolean variable as a manual lock. This example
 *              highlights the flaws of non-atomic locking mechanisms and
 *              explains why atomic operations (e.g., mutexes) are necessary.
 */

#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
long long global_counter = 0;

// Initialize a manual boolean variable which would work as lock
bool lock = false;

void *routine() {
  // Thread waits if lock is true ie. another thread is inside the lock
  while (lock)
    ;
  sleep(1); // OR sched_yield()
  // AS SOON AS WE SLEEP THIS THREAD FOR A BIT, WE RUN MULTIPLE TIMES WE CAN SEE
  // THE CONTEXT MIGHT STILL HAPPEN
  // In this region, thread has given to acess the critical section but lock is
  // not yet acquired so another thread may also get acess and then situation is
  // same as before So we need ATMOIC Locking Mechanism - Mutexes
  lock = true;
  printf("A Thread is in Critical Section\n");
  for (int i = 0; i < 200000; i++) {
    global_counter++;
  }
  lock = false; // thread releases lock to allow other thread to come when its
                // done its work in critical section
  printf("A Thread has left Critical Section\n");

  return 0;
}

int main() {

  pthread_t t1, t2;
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

  return 0;
}