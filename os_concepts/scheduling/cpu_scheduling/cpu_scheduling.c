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
#include <limits.h>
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

    double avgTAT = 0, avgWT = 0;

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
    int mini = -1;
    for (int i = 0; i < n; i++)
        if (!finished[i] && AT[i] <= currTime && (mini == -1 || BT[i] < BT[mini])) {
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
            int next = INT_MAX;
            for (int i = 0; i < n; i++)
                if (!finished[i] && AT[i] < next) next = AT[i];
            idleTime += next - currTime;
            currTime = next;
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

    double avgTAT = 0, avgWT = 0;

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
    int order[n], q[n], front = 0, size = 0, next = 0;
    int done = 0, currTime = 0, idleTime = 0;

    // Stable arrival order keeps input order for simultaneous arrivals.
    for (int i = 0; i < n; i++) {
        remBT[i] = BT[i];
        started[i] = 0;
        int j = i;
        while (j > 0 && AT[order[j - 1]] > AT[i]) {
            order[j] = order[j - 1];
            j--;
        }
        order[j] = i;
    }

    // A process can occupy at most one slot in the circular queue.
    int previous = -1;
    while (done < n) {
        if (!size && previous == -1 && next < n && currTime < AT[order[next]]) {
            idleTime += AT[order[next]] - currTime;
            currTime = AT[order[next]];
        }
        // Admit arrivals through this boundary before requeuing the expired job.
        while (next < n && AT[order[next]] <= currTime)
            q[(front + size++) % n] = order[next++];
        if (previous != -1)
            q[(front + size++) % n] = previous;

        int i = q[front];
        front = (front + 1) % n;
        size--;

        if (!started[i]) {
            RT[i] = currTime - AT[i];
            started[i] = 1;
        }

        int take = (remBT[i] < tq) ? remBT[i] : tq;
        remBT[i] -= take;
        currTime += take;

        previous = remBT[i] > 0 ? i : -1;
        if (remBT[i] == 0) {
            CT[i] = currTime;
            TAT[i] = CT[i] - AT[i];
            WT[i] = TAT[i] - BT[i];
            done++;
        }
    }

    double avgTAT = 0, avgWT = 0;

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
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) return 1;
    int AT[n], BT[n], latest = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &AT[i]) != 1 || AT[i] < 0) return 1;
        if (AT[i] > latest) latest = AT[i];
    }
    // Bound the latest possible completion time before simulating.
    int budget = INT_MAX - latest;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &BT[i]) != 1 || BT[i] <= 0 || BT[i] > budget) return 1;
        budget -= BT[i];
    }

    fcfs(n, AT, BT);
    rr(n, AT, BT, TIME_QUANTUM);
    sjf(n, AT, BT);

    return 0;
}