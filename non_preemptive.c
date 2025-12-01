#include <stdio.h>

int main() {
    int n, i, j;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int p[n], bt[n], pr[n], ft[n], tat[n], wt[n];

    // Input
    for (i = 0; i < n; i++) {
        p[i] = i + 1;
        printf("Enter burst time and priority for P%d: ", i + 1);
        scanf("%d %d", &bt[i], &pr[i]);
    }

    // Sort by priority (lower number = higher priority)
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (pr[j] < pr[i]) {
                // swap priority
                int temp = pr[i]; 
                pr[i] = pr[j];
                pr[j] = temp;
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

    // Finish time
    ft[0] = bt[0];
    for (i = 1; i < n; i++) {
        ft[i] = ft[i - 1] + bt[i];
    }

    // TAT & WT
    for (i = 0; i < n; i++) {
        tat[i] = ft[i];        // AT = 0
        wt[i] = tat[i] - bt[i];
    }

    // Output
    printf("\nP\tBT\tPR\tFT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i], bt[i], pr[i], ft[i], tat[i], wt[i]);
    }

    return 0;
}
