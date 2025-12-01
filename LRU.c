// LRU Page Replacement Algorithm - Count Page Faults

#include <stdio.h>

#define MAX_PAGES 50
#define MAX_FRAMES 10

int main() {
    int n, f;
    int ref[MAX_PAGES];
    int frame[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    int i, j, page, page_faults = 0, time = 0;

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
        last_used[i] = -1;
    }

    // LRU logic
    for (i = 0; i < n; i++) {
        page = ref[i];
        time++;
        int hit = 0;

        // check if page is already in frame
        for (j = 0; j < f; j++) {
            if (frame[j] == page) {
                hit = 1;
                last_used[j] = time;   // update last used time
                break;
            }
        }

        // if miss
        if (!hit) {
            int pos = -1;

            // find empty frame first
            for (j = 0; j < f; j++) {
                if (frame[j] == -1) {
                    pos = j;
                    break;
                }
            }

            // if no empty frame, replace least recently used
            if (pos == -1) {
                int lru_time = last_used[0];
                pos = 0;
                for (j = 1; j < f; j++) {
                    if (last_used[j] < lru_time) {
                        lru_time = last_used[j];
                        pos = j;
                    }
                }
            }

            frame[pos] = page;
            last_used[pos] = time;
            page_faults++;
        }
    }

    printf("Total page faults = %d\n", page_faults);

    return 0;
}