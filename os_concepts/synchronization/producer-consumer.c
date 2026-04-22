/*
 * File: producer-consumer.c
 * Author: PS
 * Date: 2026-03-29
 * Description: Solution to the Producer-Consumer Problem using pthreads,
 *              semaphores (empty, full) for buffer management, and a mutex
 *              for mutual exclusion to the shared buffer.
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 5  // Total slots in buffer

int buffer[BUFFER_SIZE];
int in = 0;   // Index for producer
int out = 0;  // Index for consumer

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

void* producer(void* pno) {
    int item;
    for (int i = 0; i < 5; i++) {
        item = rand() % 100;  // Produce an item

        sem_wait(&empty);            // Wait for an empty slot
        pthread_mutex_lock(&mutex);  // Lock the buffer

        buffer[in] = item;
        printf("Producer %d: Insert Item %d at %d\n", *((int*)pno), buffer[in],
               in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);  // Unlock buffer
        sem_post(&full);               // Increment full slots
    }
    return NULL;
}

void* consumer(void* cno) {
    for (int i = 0; i < 5; i++) {
        sem_wait(&full);             // Wait for a full slot
        pthread_mutex_lock(&mutex);  // Lock the buffer

        int item = buffer[out];
        printf("Consumer %d: Remove Item %d from %d\n", *((int*)cno), item,
               out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);  // Unlock buffer
        sem_post(&empty);              // Increment empty slots
    }
    return NULL;
}

int main() {
    pthread_t prod[2], cons[2];
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    int a[2] = {1, 2};  // Thread IDs

    for (int i = 0; i < 2; i++)
        pthread_create(&prod[i], NULL, producer, (void*)&a[i]);
    for (int i = 0; i < 2; i++)
        pthread_create(&cons[i], NULL, consumer, (void*)&a[i]);

    for (int i = 0; i < 2; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(cons[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}