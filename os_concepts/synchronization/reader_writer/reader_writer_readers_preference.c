/*
 * File: reader_writer_readers_preference.c
 * Author: PS
 * Date: 2026-04-15
 * Description: Implementation of the Readers-Writers Problem (Reader Preference)
 *              using pthreads, mutex, and semaphores. Demonstrates concurrent
 *              access to a shared file resource with multiple readers and writers.
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_READERS 5
#define MAX_WRITERS 3
#define MSG_SIZE 100

pthread_mutex_t mutex;
sem_t wrt;
int readCount = 0;

void* writerWrites(void* arg) {
    int id = *(int*)arg;

    sem_wait(&wrt);

    printf("\n[WRITER %d] starts\n", id);  // moved inside critical section

    FILE* file = fopen("file.txt", "a");
    fprintf(file, "Writer%d wrote this\n", id);
    fflush(file);
    fclose(file);

    sem_post(&wrt);
    return NULL;
}

void* readerReads(void* arg) {
    int id = *(int*)arg;

    // entry section
    pthread_mutex_lock(&mutex);
    readCount++;
    if (readCount == 1) sem_wait(&wrt);
    pthread_mutex_unlock(&mutex);

    // critical section (read)
    FILE* file = fopen("file.txt", "r");

    char buffer[MSG_SIZE];
    char out[4096];
    int len = 0;

    len += sprintf(out, "\n[READER %d] reads:\n", id);

    size_t bytes;
    while ((bytes = fread(buffer, 1, MSG_SIZE, file)) > 0) {
        memcpy(out + len, buffer, bytes);
        len += bytes;
    }

    fclose(file);

    write(1, out, len);  // STDOUT = 1

    pthread_mutex_lock(&mutex);
    readCount--;
    if (readCount == 0) sem_post(&wrt);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t r[MAX_READERS], w[MAX_WRITERS];
    int rid[MAX_READERS], wid[MAX_WRITERS];

    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < MAX_WRITERS; i++) {
        wid[i] = i + 1;
        pthread_create(&w[i], NULL, writerWrites, &wid[i]);
    }

    for (int i = 0; i < MAX_READERS; i++) {
        rid[i] = i + 1;
        pthread_create(&r[i], NULL, readerReads, &rid[i]);
    }

    sleep(10); // Allow threads to run for a while

    for (int i = 0; i < MAX_WRITERS; i++) pthread_join(w[i], NULL);

    for (int i = 0; i < MAX_READERS; i++) pthread_join(r[i], NULL);

    return 0;
}