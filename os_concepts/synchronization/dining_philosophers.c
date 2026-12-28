/*
 * File: dining_philosophers.c
 * Author: PS
 * Date: 2026-03-30
 * Description: Solution to the Dining Philosophers Problem using counting semaphores
 *              to prevent deadlock, with N-1 philosophers allowed in the room.
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define N 5
sem_t room;
sem_t forks[N];
int id[N];
pthread_t threads[N];

void* philosopher(void* arg) {
    int thread_id = *((int*)arg);
    for (int meal = 0; meal < 2; meal++) {
        sem_wait(&room);
        printf("\nPhilosopher %d entered the room", thread_id);
        printf("\nPhilosopher %d is thinking...", thread_id);
        sleep(1);
        int fork_left = thread_id;
        int fork_right = (thread_id + 1) % N;

        // Pick up forks in a consistent order (e.g., always smaller index first)
        sem_wait(&forks[fork_left < fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d took fork %d (first)", thread_id, (fork_left < fork_right ? fork_left : fork_right));
        sem_wait(&forks[fork_left > fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d took fork %d (second)", thread_id, (fork_left > fork_right ? fork_left : fork_right));
        printf("\nPhilosopher %d is eating...", thread_id);
        sleep(2);
        // Put down forks
        sem_post(&forks[fork_left < fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d left fork %d (first)", thread_id, (fork_left < fork_right ? fork_left : fork_right));
        sem_post(&forks[fork_left > fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d left fork %d (second)", thread_id, (fork_left > fork_right ? fork_left : fork_right));

        sem_post(&room);
        printf("\nPhilosopher %d exited the room", thread_id);
    }
    return NULL;
}

int main() {
    sem_init(&room, 0, N - 1);
    for (int i = 0; i < N; i++) {
        sem_init(&forks[i], 0, 1);
    }
    for (int i = 0; i < N; i++) {
        id[i] = i;
    }
    for (int i = 0; i < N; i++) {
        printf("\nCreating Thread %d...\n", id[i]);
        if (pthread_create(&threads[i], NULL, philosopher, &id[i]) != 0)
            return EXIT_FAILURE;
    }

    for (int i = 0; i < N; i++) pthread_join(threads[i], NULL);
    for (int i = 0; i < N; i++) sem_destroy(&forks[i]);
    sem_destroy(&room);
    putchar('\n');
    return 0;
}