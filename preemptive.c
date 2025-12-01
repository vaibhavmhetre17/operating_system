#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], rt[n], pr[n], ft[n], tat[n], wt[n];

    // Input burst time & priority
    for (i = 0; i < n; i++) {
        printf("Enter burst time and priority for P%d: ", i+1);
        scanf("%d %d", &bt[i], &pr[i]);
        rt[i] = bt[i];  // remaining time
    }

    while (completed != n) {
        int highest = -1;  // index of highest priority ready process
        int min_pr = 9999;

        // Find process with highest priority (lowest number)
        for (i = 0; i < n; i++) {
            if (rt[i] > 0 && pr[i] < min_pr) {
                min_pr = pr[i];
                highest = i;
            }
        }

        // Execute that process for 1 unit
        rt[highest]--;
        time++;

        // If finished
        if (rt[highest] == 0) {
            completed++;
            ft[highest] = time;  // finish time
        }
    }

    // Calculate TAT & WT
    for (i = 0; i < n; i++) {
        tat[i] = ft[i];         // AT = 0
        wt[i] = tat[i] - bt[i];
    }

    // Output
    printf("\nP\tBT\tPR\tFT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, bt[i], pr[i], ft[i], tat[i], wt[i]);
    }

    return 0;
}
