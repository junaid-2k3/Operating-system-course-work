// =====================================================================
// COMBINED CPU SCHEDULING ALGORITHMS (FCFS, SJF, Round Robin)
// Each section is a self-contained program. Navigate using the headers.
// =====================================================================


// ===================== 1. FCFS (First-Come, First-Served) =====================
/*
   CT  = Completion Time
   TAT = CT - Arrival Time
   WT  = TAT - Burst Time

   Example:
   P   AT  BT
   1   0   4
   2   1   3
   3   2   2

   CT  = 4, 7, 9
   TAT = 4, 6, 7
   WT  = 0, 3, 5
*/

#include <stdio.h>

int main() {
    int n = 3;
    int pid[] = {1, 2, 3};          // Process IDs: P1, P2, P3
    int at[]  = {0, 1, 2};          // Arrival Times
    int bt[]  = {4, 3, 2};          // Burst Times

    int ct[3], tat[3], wt[3];
    int i;
    int current_time = 0;

    // FCFS scheduling (Assuming already sorted by arrival time)
    for (i = 0; i < n; i++) {
        if (current_time < at[i]) {
            current_time = at[i];   // CPU idle until the process arrives
        }

        current_time += bt[i];
        ct[i] = current_time;       // Completion time
    }

    // Calculate Turnaround Time and Waiting Time
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];     // Turnaround Time
        wt[i]  = tat[i] - bt[i];    // Waiting Time
    }

    // Display results
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}

// ===================== 2. SJF (Shortest Job First – Non-preemptive) =====================
/*
   CT  = Completion Time
   TAT = CT - Arrival Time
   WT  = TAT - Burst Time

   Example:
   P   AT  BT
   1   0   6
   2   2   4
   3   3   2
   4   5   1

   CT  = 6, 13, 9, 7
   TAT = 6, 11, 6, 2
   WT  = 0, 7, 4, 1
*/

#include <stdio.h>

int main() {
    int n = 4;   // number of processes

    int pid[] = {1, 2, 3, 4};        // Process IDs
    int at[]  = {0, 2, 3, 5};        // Arrival Times
    int bt[]  = {6, 4, 2, 1};        // Burst Times

    int ct[n], tat[n], wt[n];
    int done[n];   // to track completion

    int i;
    int completed = 0, current_time = 0;
    int smallest, flag;

    // initialize done[] = 0
    for (i = 0; i < n; i++) {
        done[i] = 0;
    }

    // Scheduling loop
    while (completed < n) {

        smallest = -1;
        flag = 0;

        // Find available shortest process
        for (i = 0; i < n; i++) {
            if (!done[i] && at[i] <= current_time) {
                if (smallest == -1 || bt[i] < bt[smallest]) {
                    smallest = i;
                    flag = 1;
                }
            }
        }

        // If no process arrived -> CPU idle
        if (!flag) {
            current_time++;
            continue;
        }

        // Execute selected process
        current_time += bt[smallest];
        ct[smallest] = current_time;
        done[smallest] = 1;
        completed++;
    }

    // Calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i]  = tat[i] - bt[i];
    }

    // Print result
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}

// ===================== 3. RR (Round Robin) =====================
/*
   P   AT   BT
   1   0    5
   2   2    1
   3   4    3

   Time Quantum = 3
   CT  = 5, 4, 7   (after adjustment, see code)
   TAT = 5, 2, 3
   WT  = 0, 1, 0
*/

#include <stdio.h>

int main() {
    
    int n = 3; // number of processes
    int pid[] = {1, 2, 3};
    int at[]  = {0, 2, 4}; 
    int bt[]  = {5, 1, 3};

    int tq = 3; // Time Quantum

    int remaining[3];
    int ct[3], tat[3], wt[3];

    int completed = 0;
    int current_time = 0;
    int i;

    // initialize remaining burst time = burst time
    for (i = 0; i < n; i++) {
        remaining[i] = bt[i];
    }

    while (completed < n) {
        int executed = 0;

        for (i = 0; i < n; i++) {
            
            // process must have arrived and must have remaining time
            if (remaining[i] > 0 && at[i] <= current_time) {

                executed = 1;

                if (remaining[i] > tq) { 
                    current_time += tq;
                    remaining[i] -= tq;
                } 
                else {
                    current_time += remaining[i];
                    ct[i] = current_time;
                    remaining[i] = 0;
                    completed++;
                }
            }
        }

        // CPU idle handling
        if (!executed) {
            current_time++;
        }
    }

    // calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // print table
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}

// =====================================================================
// NOTE: The file above contains three separate `main()` functions.
// To compile a specific algorithm, copy only that section into its own
// .c file, or comment out the others. Use the comment headers to
// navigate quickly.
// =====================================================================