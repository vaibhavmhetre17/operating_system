#include <stdio.h>

int main() {
    int n, i, j;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int p[n], bt[n], ft[n], tat[n], wt[n];
    int temp;

    // Input burst times
    printf("Enter burst time of each process:\n");
    for (i = 0; i < n; i++) {
        p[i] = i + 1;  // process ID
        printf("P%d: ", p[i]);
        scanf("%d", &bt[i]);
    }

    // Sort processes by burst time (SJF - non preemptive)
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (bt[j] < bt[i]) {
                // swap burst time
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;
                // swap process ID
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate Finish Time
    ft[0] = bt[0];
    for (i = 1; i < n; i++) {
        ft[i] = ft[i - 1] + bt[i];
    }

    // Calculate Turnaround Time & Waiting Time
    for (i = 0; i < n; i++) {
        tat[i] = ft[i];        // arrival time = 0
        wt[i] = tat[i] - bt[i];
    }

    // Display
    printf("\nP\tBT\tFT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               p[i], bt[i], ft[i], tat[i], wt[i]);
    }

    return 0;
}