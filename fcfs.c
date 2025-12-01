#include <stdio.h>

int main() {
    int n, i;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], ft[n], tat[n], wt[n];

    printf("Enter burst time of each process:\n");
    for (i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    // Calculate Finish Time
    ft[0] = bt[0];
    for (i = 1; i < n; i++) {
        ft[i] = ft[i - 1] + bt[i];
    }

    // Calculate Turnaround Time & Waiting Time
    for (i = 0; i < n; i++) {
        tat[i] = ft[i];         // Arrival time = 0 for all
        wt[i] = tat[i] - bt[i];
    }

    // Display Output
    printf("\nP\tBT\tFT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i + 1, bt[i], ft[i], tat[i], wt[i]);
    }

    return 0;
}
