/*
 * File: cpu_scheduling.c
 * Author: PS
 * Date: 2026-03-25
 * Description: Implementation of various CPU scheduling algorithms:
 *              First-Come, First-Served (FCFS), Shortest Job First (SJF),
 *              and Round Robin (RR). Calculates Completion Time (CT),
 *              Turnaround Time (TAT), Waiting Time (WT), and Response Time (RT).
 */

#include <stdio.h>
#define TIME_QUANTUM 2

void fcfs(int n, int AT[], int BT[]) {
    int CT[n], TAT[n], WT[n], RT[n], finished[n];
    int currTime = 0, done = 0, idleTime = 0;

    for (int i = 0; i < n; i++) finished[i] = 0;

    while (done < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!finished[i] && (idx == -1 || AT[i] < AT[idx])) idx = i;

        if (currTime < AT[idx]) {
            idleTime += (AT[idx] - currTime);
            currTime = AT[idx];
        }

        RT[idx] = currTime - AT[idx];
        CT[idx] = currTime + BT[idx];
        currTime = CT[idx];

        TAT[idx] = CT[idx] - AT[idx];
        WT[idx] = TAT[idx] - BT[idx];

        finished[idx] = 1;
        done++;
    }

    float avgTAT = 0, avgWT = 0;

    printf("\nFCFS:\nP AT BT CT TAT WT RT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d %d %d %d %d %d %d\n", i + 1, AT[i], BT[i], CT[i], TAT[i],
               WT[i], RT[i]);
        avgTAT += TAT[i];
        avgWT += WT[i];
    }

    printf("Avg TAT=%.2f Avg WT=%.2f Idle=%d\n", avgTAT / n, avgWT / n,
           idleTime);
}

int findminBT(int BT[], int finished[], int AT[], int currTime, int n) {
    int min = 10000, mini = -1;
    for (int i = 0; i < n; i++)
        if (!finished[i] && AT[i] <= currTime && BT[i] < min) {
            min = BT[i];
            mini = i;
        }
    return mini;
}

void sjf(int n, int AT[], int BT[]) {
    int CT[n], WT[n], TAT[n], RT[n], finished[n];
    int currTime = 0, done = 0, idleTime = 0;

    for (int i = 0; i < n; i++) finished[i] = 0;

    while (done < n) {
        int index = findminBT(BT, finished, AT, currTime, n);

        if (index == -1) {
            currTime++;
            idleTime++;
            continue;
        }

        RT[index] = currTime - AT[index];
        CT[index] = currTime + BT[index];
        currTime = CT[index];

        TAT[index] = CT[index] - AT[index];
        WT[index] = TAT[index] - BT[index];

        finished[index] = 1;
        done++;
    }

    float avgTAT = 0, avgWT = 0;

    printf("\nSJF:\nP AT BT CT TAT WT RT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d %d %d %d %d %d %d\n", i + 1, AT[i], BT[i], CT[i], TAT[i],
               WT[i], RT[i]);
        avgTAT += TAT[i];
        avgWT += WT[i];
    }

    printf("Avg TAT=%.2f Avg WT=%.2f Idle=%d\n", avgTAT / n, avgWT / n,
           idleTime);
}

void rr(int n, int AT[], int BT[], int tq) {
    int remBT[n], CT[n], TAT[n], WT[n], RT[n], started[n];
    int q[1000], f = 0, r = 0, done = 0, currTime = 0, idleTime = 0;

    for (int i = 0; i < n; i++) {
        remBT[i] = BT[i];
        started[i] = 0;
    }

    while (done < n) {
        for (int i = 0; i < n; i++)
            if (AT[i] == currTime) q[r++] = i;

        if (f == r) {
            currTime++;
            idleTime++;
            continue;
        }

        int i = q[f++];

        if (!started[i]) {
            RT[i] = currTime - AT[i];
            started[i] = 1;
        }

        int take = (remBT[i] < tq) ? remBT[i] : tq;
        remBT[i] -= take;
        currTime += take;

        for (int j = 0; j < n; j++)
            if (AT[j] > currTime - take && AT[j] <= currTime) q[r++] = j;

        if (remBT[i] > 0)
            q[r++] = i;
        else {
            CT[i] = currTime;
            TAT[i] = CT[i] - AT[i];
            WT[i] = TAT[i] - BT[i];
            done++;
        }
    }

    float avgTAT = 0, avgWT = 0;

    printf("\nRR:\nP AT BT CT TAT WT RT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d %d %d %d %d %d %d\n", i + 1, AT[i], BT[i], CT[i], TAT[i],
               WT[i], RT[i]);
        avgTAT += TAT[i];
        avgWT += WT[i];
    }

    printf("Avg TAT=%.2f Avg WT=%.2f Idle=%d\n", avgTAT / n, avgWT / n,
           idleTime);
}

int main() {
    int n;
    scanf("%d", &n);

    int AT[n], BT[n];

    for (int i = 0; i < n; i++) scanf("%d", &AT[i]);
    for (int i = 0; i < n; i++) scanf("%d", &BT[i]);

    fcfs(n, AT, BT);
    rr(n, AT, BT, TIME_QUANTUM);
    sjf(n, AT, BT);

    return 0;
}