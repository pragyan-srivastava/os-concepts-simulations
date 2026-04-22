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
    while (1) {
        sem_wait(&room);
        printf("\nPhilosopher %d entered the room", thread_id);
        printf("\nPhilosopher %d is thinking...", thread_id);
        sleep(1);
        int fork_left = thread_id;
        int fork_right = (thread_id + 1) % N;

        // Pick up forks in a consistent order (e.g., always smaller index first)
        sem_wait(&forks[fork_left < fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d took fork %d (L)", thread_id, (fork_left < fork_right ? fork_left : fork_right));
        sem_wait(&forks[fork_left > fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d took fork %d (R)", thread_id, (fork_left > fork_right ? fork_left : fork_right));
        printf("\nPhilosopher %d is eating...", thread_id);
        sleep(2);
        // Put down forks
        sem_post(&forks[fork_left < fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d left fork %d (L)", thread_id, (fork_left < fork_right ? fork_left : fork_right));
        sem_post(&forks[fork_left > fork_right ? fork_left : fork_right]);
        printf("\nPhilosopher %d left fork %d (R)", thread_id, (fork_left > fork_right ? fork_left : fork_right));

        sem_post(&room);
        printf("\nPhilosopher %d exited the room", thread_id);
    }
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
        pthread_create(&threads[i], NULL, philosopher, &id[i]);
    }

    // for (int i = 0; i < N; i++) {
    //     printf("\nThread %d has finished, waiting for others...\n", id[i]);
    //     pthread_join(threads[i], NULL);
    // }

    return 0;
}