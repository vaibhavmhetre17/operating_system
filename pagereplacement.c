// Optimal Page Replacement Algorithm - Count Page Faults

#include <stdio.h>

#define MAX_PAGES 50
#define MAX_FRAMES 10

int main() {
    int n, f;
    int ref[MAX_PAGES];
    int frame[MAX_FRAMES];
    int i, j, k, page, page_faults = 0;

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);

    printf("Enter reference string (page numbers):\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &ref[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // initialize frames as empty
    for (i = 0; i < f; i++) {
        frame[i] = -1;
    }

    // Optimal page replacement logic
    for (i = 0; i < n; i++) {
        page = ref[i];
        int hit = 0;

        // check if page already in any frame
        for (j = 0; j < f; j++) {
            if (frame[j] == page) {
                hit = 1;
                break;
            }
        }

        // if page fault
        if (!hit) {
            int pos = -1;

            // check for empty frame first
            for (j = 0; j < f; j++) {
                if (frame[j] == -1) {
                    pos = j;
                    break;
                }
            }

            // if no empty frame, find optimal victim
            if (pos == -1) {
                int farthest = -1;
                pos = 0;

                for (j = 0; j < f; j++) {
                    int next_use = -1;
                    for (k = i + 1; k < n; k++) {
                        if (frame[j] == ref[k]) {
                            next_use = k;
                            break;
                        }
                    }
                    // if page not used again, replace it
                    if (next_use == -1) {
                        pos = j;
                        break;
                    }
                    // choose page with farthest next use
                    if (next_use > farthest) {
                        farthest = next_use;
                        pos = j;
                    }
                }
            }

            frame[pos] = page;
            page_faults++;
        }
    }

    printf("Total page faults = %d\n", page_faults);

    return 0;
}
