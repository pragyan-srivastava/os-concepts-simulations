/*
 * File: reader_writer_writers_preference.c
 * Author: PS
 * Date: 2026-04-05
 * Description: Implementation of the Readers-Writers Problem (Writers Preference)
 *              using a mutex and condition variables. Once a writer registers,
 *              new readers wait until all pending writers have finished.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h> // For time(NULL) in fprintf

#define MAX_READERS 5
#define MAX_WRITERS 3
#define MSG_SIZE 100

pthread_mutex_t gate = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t can_read = PTHREAD_COND_INITIALIZER;
pthread_cond_t can_write = PTHREAD_COND_INITIALIZER;
int active_readers, waiting_writers, writing;

void *writerWrites(void *arg) {
    int id = *(int *)arg;
    int sleep_time;

    while (1) {
        sleep_time = rand() % 3 + 1; // Simulate work before attempting to write
        sleep(sleep_time);

        pthread_mutex_lock(&gate);
        waiting_writers++;
        while (writing || active_readers)
            pthread_cond_wait(&can_write, &gate);
        waiting_writers--;
        writing = 1;
        pthread_mutex_unlock(&gate);

        printf("\n[WRITER %d] starts writing (after %d sec)\n", id, sleep_time);

        FILE *file = fopen("file.txt", "a");
        if (file == NULL) {
            perror("Error opening file for writing");
            exit(EXIT_FAILURE);
        }
        fprintf(file, "Writer %d wrote this at time %ld\n", id, time(NULL));
        fflush(file);
        fclose(file);

        printf("[WRITER %d] finishes writing\n", id);

        pthread_mutex_lock(&gate);
        writing = 0;
        if (waiting_writers) pthread_cond_signal(&can_write);
        else pthread_cond_broadcast(&can_read);
        pthread_mutex_unlock(&gate);

        sleep_time = rand() % 3 + 1; // Simulate work after writing
        sleep(sleep_time);
    }
    return NULL;
}

void *readerReads(void *arg) {
    int id = *(int *)arg;
    int sleep_time;

    while (1) {
        sleep_time = rand() % 3 + 1; // Simulate work before attempting to read
        sleep(sleep_time);

        pthread_mutex_lock(&gate);
        while (writing || waiting_writers)
            pthread_cond_wait(&can_read, &gate);
        active_readers++;
        pthread_mutex_unlock(&gate);

        printf("[READER %d] starts reading (after %d sec)\n", id, sleep_time);

        FILE *file = fopen("file.txt", "r");
        if (file == NULL) {
            perror("Opening file.txt");
            exit(EXIT_FAILURE);
        }
        char buffer[MSG_SIZE];
        printf("--- Content read by Reader %d ---\n", id);
        while (fgets(buffer, MSG_SIZE, file)) printf("%s", buffer);
        printf("--- End Content for Reader %d ---\n", id);
        fclose(file);

        pthread_mutex_lock(&gate);
        if (--active_readers == 0) pthread_cond_signal(&can_write);
        pthread_mutex_unlock(&gate);

        sleep_time = rand() % 3 + 1; // Simulate work after reading
        sleep(sleep_time);
    }
    return NULL;
}

int main() {
    pthread_t readers[MAX_READERS];
    pthread_t writers[MAX_WRITERS];
    int reader_ids[MAX_READERS];
    int writer_ids[MAX_WRITERS];

    // Clear file.txt initially
    FILE *file = fopen("file.txt", "w");
    if (file == NULL) {
        perror("Error creating file.txt");
        return 1;
    }
    fclose(file);


    // Create writer threads
    for (int i = 0; i < MAX_WRITERS; i++) {
        writer_ids[i] = i + 1;
        if (pthread_create(&writers[i], NULL, writerWrites, &writer_ids[i]) != 0) {
            perror("Failed to create writer thread");
            return 1;
        }
    }

    // Create reader threads
    for (int i = 0; i < MAX_READERS; i++) {
        reader_ids[i] = i + 1;
        if (pthread_create(&readers[i], NULL, readerReads, &reader_ids[i]) != 0) {
            perror("Failed to create reader thread");
            return 1;
        }
    }

    printf("Press Ctrl+C to terminate.\n");
    for (int i = 0; i < MAX_WRITERS; i++) pthread_join(writers[i], NULL);
    for (int i = 0; i < MAX_READERS; i++) pthread_join(readers[i], NULL);
    return 0;
}
