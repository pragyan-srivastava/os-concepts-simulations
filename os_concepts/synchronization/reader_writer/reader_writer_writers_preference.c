/*
 * File: reader_writer_writers_preference.c
 * Author: PS
 * Date: 2026-04-05
 * Description: Implementation of the Readers-Writers Problem (Writers Preference)
 *              using pthreads and semaphores. This solution prioritizes writers,
 *              meaning a writer arriving will prevent new readers from starting
 *              until the writer has finished.
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h> // For time(NULL) in fprintf

#define MAX_READERS 5
#define MAX_WRITERS 3
#define MSG_SIZE 100

// Semaphores and Mutex for synchronization
sem_t read_lock;  // Controls access to read_count
sem_t write_lock; // Controls access to the shared resource (file)
sem_t service_queue; // Ensures writers don't starve (or readers don't starve writers)

int read_count = 0; // Number of readers currently in the critical section

void *writerWrites(void *arg) {
    int id = *(int *)arg;
    int sleep_time;

    while (1) {
        sleep_time = rand() % 3 + 1; // Simulate work before attempting to write
        sleep(sleep_time);

        sem_wait(&service_queue); // Wait in line for service (prevents writer starvation)
        sem_wait(&write_lock);    // Acquire write lock (exclusive access)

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

        sem_post(&write_lock);    // Release write lock
        sem_post(&service_queue); // Allow next in line to proceed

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

        sem_wait(&service_queue); // Wait in line for service (prevents writer starvation)
        sem_wait(&read_lock);     // Acquire read_count lock
        read_count++;
        if (read_count == 1) {    // First reader acquires write_lock to block writers
            sem_wait(&write_lock);
        }
        sem_post(&read_lock);     // Release read_count lock
        sem_post(&service_queue); // Allow next in line to proceed

        printf("[READER %d] starts reading (after %d sec)\n", id, sleep_time);

        FILE *file = fopen("file.txt", "r");
        if (file == NULL) {
            // If file doesn't exist yet, it's okay, but handle appropriately
            // For this example, we'll just print a message and continue
            printf("[READER %d] could not open file.txt yet. Creating it for initial writes.\n", id);
            file = fopen("file.txt", "w"); // Create it if it doesn't exist
            if (file != NULL) {
                 fclose(file);
                 file = fopen("file.txt", "r"); // Re-open for reading
            }
        }
        
        if (file != NULL) {
            char buffer[MSG_SIZE];
            printf("--- Content read by Reader %d ---\n", id);
            while (fgets(buffer, MSG_SIZE, file) != NULL) {
                printf("%s", buffer);
            }
            printf("--- End Content for Reader %d ---\n", id);
            fclose(file);
        } else {
             perror("Error opening file for reading after creation attempt");
        }


        printf("[READER %d] finishes reading\n", id);

        sem_wait(&read_lock);     // Acquire read_count lock
        read_count--;
        if (read_count == 0) {    // Last reader releases write_lock to allow writers
            sem_post(&write_lock);
        }
        sem_post(&read_lock);     // Release read_count lock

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

    // Initialize semaphores
    sem_init(&read_lock, 0, 1);     // Binary semaphore (mutex) for read_count
    sem_init(&write_lock, 0, 1);    // Binary semaphore (mutex) for resource access
    sem_init(&service_queue, 0, 1); // Binary semaphore to enforce order (writer preference)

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

    // Let threads run for a while
    printf("\n--- Starting Readers-Writers (Writers Preference) Simulation ---\n");
    printf("Press Ctrl+C to terminate.\n\n");
    while(1) { sleep(100); } // Main thread sleeps indefinitely

    // Clean up (these lines will not be reached in this infinite loop example)
    // In a real application, proper shutdown would be implemented.
    for (int i = 0; i < MAX_WRITERS; i++) pthread_join(writers[i], NULL);
    for (int i = 0; i < MAX_READERS; i++) pthread_join(readers[i], NULL);

    sem_destroy(&read_lock);
    sem_destroy(&write_lock);
    sem_destroy(&service_queue);

    return 0;
}