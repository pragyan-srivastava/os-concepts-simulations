/*
 * File: priority_scheduling.c
 * Author: PS
 * Date: 2026-03-25
 * Description: Implementation of the non-preemptive Priority Scheduling algorithm.
 *              Processes are executed based on their priority (lower number = higher priority).
 *              FCFS is used for tie-breaking processes with the same priority.
 *              Calculates and displays Completion Time (CT), Turnaround Time (TAT),
 *              Waiting Time (WT), and Response Time (RT).
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_PROCESSES 10

// Structure to hold process information
typedef struct Process {
    int pid; // Process ID
    int arrival_time;
    int burst_time;
    int priority; // Lower number indicates higher priority
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
    int remaining_burst_time; // For preemptive, but will use for non-preemptive as well for consistency
    int has_started; // Flag to check if process has started
} Process;

// Function to find the process with the highest priority that has arrived
int findHighestPriorityProcess(Process processes[], int n, int current_time, int finished_status[]) {
    int highest_priority = INT_MAX;
    int selected_process_idx = -1;

    for (int i = 0; i < n; i++) {
        if (finished_status[i] == 0 && processes[i].arrival_time <= current_time) {
            if (processes[i].priority < highest_priority) {
                highest_priority = processes[i].priority;
                selected_process_idx = i;
            } else if (processes[i].priority == highest_priority) {
                // If priorities are same, use FCFS (earlier arrival time)
                if (selected_process_idx == -1 || processes[i].arrival_time < processes[selected_process_idx].arrival_time) {
                    selected_process_idx = i;
                }
            }
        }
    }
    return selected_process_idx;
}

void priority_scheduling(Process processes[], int n) {
    int current_time = 0;
    int completed_processes = 0;
    int finished_status[n]; // 0: not finished, 1: finished

    // Make a copy of processes to work with, as original array might be needed elsewhere
    Process procs[MAX_PROCESSES];
    for (int i = 0; i < n; i++) {
        procs[i] = processes[i];
        finished_status[i] = 0;
        procs[i].remaining_burst_time = procs[i].burst_time; // Initialize remaining burst time
        procs[i].has_started = 0;
    }

    printf("\n--- Priority Scheduling (Non-Preemptive) ---\n");
    printf("PID\tAT\tBT\tPrio\tCT\tTAT\tWT\tRT\n");

    while (completed_processes < n) {
        int idx = findHighestPriorityProcess(procs, n, current_time, finished_status);

        if (idx == -1) { // No process ready to execute, increment time
            current_time++;
            continue;
        }

        // Mark response time if not started yet
        if (procs[idx].has_started == 0) {
            procs[idx].response_time = current_time - procs[idx].arrival_time;
            procs[idx].has_started = 1;
        }

        // Execute the process (non-preemptive)
        current_time += procs[idx].burst_time;
        procs[idx].completion_time = current_time;
        procs[idx].turnaround_time = procs[idx].completion_time - procs[idx].arrival_time;
        procs[idx].waiting_time = procs[idx].turnaround_time - procs[idx].burst_time;

        finished_status[idx] = 1;
        completed_processes++;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               procs[idx].pid, procs[idx].arrival_time, procs[idx].burst_time, procs[idx].priority,
               procs[idx].completion_time, procs[idx].turnaround_time,
               procs[idx].waiting_time, procs[idx].response_time);
    }

    float total_tat = 0, total_wt = 0, total_rt = 0;
    for (int i = 0; i < n; i++) {
        total_tat += procs[i].turnaround_time;
        total_wt += procs[i].waiting_time;
        total_rt += procs[i].response_time;
    }

    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Response Time: %.2f\n", total_rt / n);
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_PROCESSES) {
        printf("Invalid number of processes. Max %d.\n", MAX_PROCESSES);
        return 1;
    }

    Process processes[MAX_PROCESSES];

    printf("Enter Arrival Time, Burst Time, and Priority for each process:\n");
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("P%d (AT BT Prio): ", processes[i].pid);
        scanf("%d %d %d", &processes[i].arrival_time, &processes[i].burst_time, &processes[i].priority);
    }

    priority_scheduling(processes, n);

    return 0;
}