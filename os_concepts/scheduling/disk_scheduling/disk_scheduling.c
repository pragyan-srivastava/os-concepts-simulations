/*
 * File: disk_scheduling.c
 * Author: PS
 * Date: 2026-04-20
 * Description: Implementation of various Disk Scheduling Algorithms:
 *              FCFS, SSTF, SCAN, C-SCAN, LOOK, and C-LOOK.
 *              Calculates the total head movement for a given set of disk requests.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CYLINDER_MAX 199

int cmp(const void* a, const void* b) { return (*(int*)a - *(int*)b); }

// FCFS
double FCFS(int req[], int n, int head) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += abs(head - req[i]);
        head = req[i];
    }
    return sum;
}

// SSTF
double SSTF(int req[], int n, int head) {
    int* vis = calloc(n, sizeof(int));
    double sum = 0;

    for (int i = 0; i < n; i++) {
        int idx = -1, min = 1e9;

        for (int j = 0; j < n; j++) {
            if (!vis[j] && abs(head - req[j]) < min) {
                min = abs(head - req[j]);
                idx = j;
            }
        }

        vis[idx] = 1;
        sum += abs(head - req[idx]);
        head = req[idx];
    }

    free(vis);
    return sum;
}

// SCAN (right direction first)
double SCAN(int req[], int n, int head) {
    qsort(req, n, sizeof(int), cmp);

    double sum = 0;
    int i;

    for (i = 0; i < n; i++)
        if (req[i] >= head) break;

    // right
    for (int j = i; j < n; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    // go to end
    sum += abs(head - CYLINDER_MAX);
    head = CYLINDER_MAX;

    // left
    for (int j = i - 1; j >= 0; j--) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    return sum;
}

// CSCAN
double CSCAN(int req[], int n, int head) {
    qsort(req, n, sizeof(int), cmp);

    double sum = 0;
    int i;

    for (i = 0; i < n; i++)
        if (req[i] >= head) break;

    // right
    for (int j = i; j < n; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    // go to end
    sum += abs(head - CYLINDER_MAX);

    // jump to 0
    sum += CYLINDER_MAX;
    head = 0;

    // left (from start)
    for (int j = 0; j < i; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    return sum;
}

// LOOK
double LOOK(int req[], int n, int head) {
    qsort(req, n, sizeof(int), cmp);

    double sum = 0;
    int i;

    for (i = 0; i < n; i++)
        if (req[i] >= head) break;

    // right
    for (int j = i; j < n; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    // left
    for (int j = i - 1; j >= 0; j--) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    return sum;
}

// CLOOK
double CLOOK(int req[], int n, int head) {
    qsort(req, n, sizeof(int), cmp);

    double sum = 0;
    int i;

    for (i = 0; i < n; i++)
        if (req[i] >= head) break;

    // right
    for (int j = i; j < n; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    // jump to lowest
    if (i > 0) {
        sum += abs(head - req[0]);
        head = req[0];
    }

    // remaining
    for (int j = 1; j < i; j++) {
        sum += abs(head - req[j]);
        head = req[j];
    }

    return sum;
}

int main() {
    int n, head;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n];

    printf("Enter request sequence:\n");
    for (int i = 0; i < n; i++) scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nFCFS   = %.2lf\n", FCFS(req, n, head));
    printf("SSTF   = %.2lf\n", SSTF(req, n, head));
    printf("SCAN   = %.2lf\n", SCAN(req, n, head));
    printf("CSCAN  = %.2lf\n", CSCAN(req, n, head));
    printf("LOOK   = %.2lf\n", LOOK(req, n, head));
    printf("CLOOK  = %.2lf\n", CLOOK(req, n, head));

    return 0;
}