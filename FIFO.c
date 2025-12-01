// FIFO Page Replacement Algorithm - Count Page Faults

#include <stdio.h>

int main() {
    int n, f, i, j, k, page_faults = 0, index = 0;

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);

    int ref[n];
    printf("Enter reference string (page numbers):\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &ref[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    int frame[f];
    for (i = 0; i < f; i++)
        frame[i] = -1;   // empty frames

    // FIFO logic
    for (i = 0; i < n; i++) {
        int page = ref[i];
        int hit = 0;

        // check if page is already in frame
        for (j = 0; j < f; j++) {
            if (frame[j] == page) {
                hit = 1;
                break;
            }
        }

        // if miss, replace using FIFO
        if (!hit) {
            frame[index] = page;
            index = (index + 1) % f;
            page_faults++;
        }
    }

    printf("Total page faults = %d\n", page_faults);

    return 0;
}
