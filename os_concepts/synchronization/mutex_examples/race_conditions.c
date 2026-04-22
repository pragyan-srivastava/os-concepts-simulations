/*
 * File: race_conditions.c
 * Author: PS
 * Date: 2026-03-14
 * Description: Demonstrates a classic race condition where multiple threads
 *              increment a shared global variable concurrently without
 *              proper synchronization, leading to unpredictable results.
 */

#include <pthread.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

long long global_counter = 0;
// For MORE: `gcc -S 7race_conditions.c`  -- Compile to Assembly Code
void *routine() {
  for (int i = 0; i < 20000; i++) {
    // for small iteration mordern cpu may not allow context swritch
    // so result will be as expected for smaller iteration but for
    // larger number of iteration that chances of a context switch in
    // between increases
    global_counter++;
  }
  return 0;
}

int main() {

  pthread_t t1, t2;
  // Here both Thread are trying to increment the SAME shared variable, at low
  // level increment operation is NOT ATOMIC so it may happen that thread1
  // started to increment procedure (copy  value to its register(not shared))
  // and in between conxtext switch happens now the value is incremented by
  // thread 2 and thread 1 knows the old value only, now when thread 1 gets back
  // CPU, it might increment old copied register value which is now not correct
  // and then update it with wrong value, this might happen again and again
  // giving unpredictable results This is RACE CONDITIONS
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
         global_counter); // for 20000, output should be 40000 but it is not
                          // that beacuse of race conditions
}