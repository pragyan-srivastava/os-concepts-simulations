/*
 * File: bankers_algorithm.c
 * Author: PS
 * Date: 2026-03-15
 * Description: Implementation of the Banker's Algorithm to find all safe sequences
 *              in a system with multiple processes and resources, preventing deadlocks.
 */

#include <stdio.h>
#include <limits.h>
#include <string.h>

#define MAX 10

int n, m;
int allocation[MAX][MAX], max[MAX][MAX], need[MAX][MAX];
int available[MAX];
int finish[MAX];
int safeSeq[MAX];

// Function to check if need <= available
int canExecute(int i) {
    for (int j = 0; j < m; j++) {
        if (need[i][j] > available[j]) return 0;
    }
    return 1;
}

// Backtracking function
void findSafeSequences(int count) {
    if (count == n) {
        // Found one safe sequence
        for (int i = 0; i < n; i++) {
            printf("P%d ", safeSeq[i]);
        }
        printf("\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!finish[i] && canExecute(i)) {
            // Choose process i
            finish[i] = 1;
            safeSeq[count] = i;

            // Save available
            int temp[MAX];
            for (int j = 0; j < m; j++) {
                temp[j] = available[j];
                available[j] += allocation[i][j];
            }

            // Recurse
            findSafeSequences(count + 1);

            // Backtrack
            finish[i] = 0;
            for (int j = 0; j < m; j++) {
                available[j] = temp[j];
            }
        }
    }
}

// Try a request on a copy of the available vector. Commit only if safe.
int requestResources(int pid, int request[]) {
    int work[MAX], done[MAX] = {0};
    for (int j = 0; j < m; j++) {
        if (request[j] < 0 || request[j] > need[pid][j]) {
            puts("Invalid request");
            return 1;
        }
    }
    for (int j = 0; j < m; j++) {
        if (request[j] > available[j]) {
            puts("Wait: resources unavailable");
            return 0;
        }
        work[j] = available[j] - request[j];
    }
    for (int count = 0; count < n; count++) {
        int i;
        for (i = 0; i < n; i++) {
            if (done[i]) continue;
            int j;
            for (j = 0; j < m; j++)
                if (need[i][j] - (i == pid ? request[j] : 0) > work[j]) break;
            if (j == m) break;
        }
        if (i == n) {
            puts("Wait: unsafe state");
            return 0;
        }
        done[i] = 1;
        safeSeq[count] = i;
        for (int j = 0; j < m; j++)
            work[j] += allocation[i][j] + (i == pid ? request[j] : 0);
    }
    for (int j = 0; j < m; j++) {
        available[j] -= request[j];
        allocation[pid][j] += request[j];
        need[pid][j] -= request[j];
    }
    printf("Granted. Safe sequence:");
    for (int i = 0; i < n; i++) printf(" P%d", safeSeq[i]);
    puts("");
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 2 || (argc == 2 && strcmp(argv[1], "--request"))) return 1;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;

    printf("Enter number of resources: ");
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX) return 1;

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) if (scanf("%d", &allocation[i][j]) != 1 || allocation[i][j] < 0) return 1;

    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) if (scanf("%d", &max[i][j]) != 1 || max[i][j] < allocation[i][j]) return 1;

    printf("\nEnter Available Resources:\n");
    for (int j = 0; j < m; j++) if (scanf("%d", &available[j]) != 1 || available[j] < 0) return 1;

    // Calculate Need
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) need[i][j] = max[i][j] - allocation[i][j];

    for (int j = 0; j < m; j++) {
        int total = available[j];
        for (int i = 0; i < n; i++) {
            if (allocation[i][j] > INT_MAX - total) return 1;
            total += allocation[i][j];
        }
    }
    if (argc == 2) {
        int pid, request[MAX];
        printf("\nEnter process index (0-based) and request vector:\n");
        if (scanf("%d", &pid) != 1 || pid < 0 || pid >= n) return 1;
        for (int j = 0; j < m; j++)
            if (scanf("%d", &request[j]) != 1) return 1;
        return requestResources(pid, request);
    }

    printf("\nAll Safe Sequences:\n");
    findSafeSequences(0);

    return 0;
}