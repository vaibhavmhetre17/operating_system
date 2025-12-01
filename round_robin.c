#include <stdio.h>

int main() {
    int n, i, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], rt[n], ft[n], tat[n], wt[n];
    printf("Enter burst time for each process:\n");
    for (i = 0; i < n; i++) {
        printf("P%d: ", i+1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i]; // remaining time
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int time = 0, done;

    while (1) {
        done = 1;  // assume all finished

        for (i = 0; i < n; i++) {
            if (rt[i] > 0) {
                done = 0;  // still pending

                if (rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                } else {
                    time += rt[i];
                    rt[i] = 0;
                    ft[i] = time;  // finish time
                }
            }
        }

        if (done == 1)
            break;
    }

    // Calculate TAT & WT
    for (i = 0; i < n; i++) {
        tat[i] = ft[i];
        wt[i] = tat[i] - bt[i];
    }

    // Output
    printf("\nP\tBT\tFT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i+1, bt[i], ft[i], tat[i], wt[i]);
    }

    return 0;
}
