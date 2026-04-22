/*
 * File: bankers_algorithm.c
 * Author: PS
 * Date: 2026-03-15
 * Description: Implementation of the Banker's Algorithm to find all safe sequences
 *              in a system with multiple processes and resources, preventing deadlocks.
 */

#include <stdio.h>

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

int main() {
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%d", &allocation[i][j]);

    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%d", &max[i][j]);

    printf("\nEnter Available Resources:\n");
    for (int j = 0; j < m; j++) scanf("%d", &available[j]);

    // Calculate Need
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) need[i][j] = max[i][j] - allocation[i][j];

    // Initialize finish
    for (int i = 0; i < n; i++) finish[i] = 0;

    printf("\nAll Safe Sequences:\n");
    findSafeSequences(0);

    return 0;
}