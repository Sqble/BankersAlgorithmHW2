#include <stdio.h>
#include <stdlib.h>

/*
    File format:

    process_count resource_count
    MAX_P0_A MAX_P0_B MAX_P0_C
    ...
    MAX_P4_A MAX_P4_B MAX_P4_C
    ALLOC_P0_A ALLOC_P0_B ALLOC_P0_C
    ...
    ALLOC_P4_A ALLOC_P4_B ALLOC_P4_C
    AVAILABLE_A AVAILABLE_B AVAILABLE_C
*/

int main() {
    int n, m;
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Could not open input file.\n");
        return 1;
    }

    fscanf(fp, "%d %d", &n, &m);

    int max[n][m], alloc[n][m], need[n][m];
    int avail[m], finish[n];
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fscanf(fp, "%d", &max[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fscanf(fp, "%d", &alloc[i][j]);
        }
    }
    
    for (int j = 0; j < m; j++) {
        fscanf(fp, "%d", &avail[j]);
    }

    fclose(fp);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    int* safeSeq = malloc(n * sizeof(int));
    int count = 0;

    for (int i = 0; i < n; i++) {
        finish[i] = 0;
    }

    // safety algorithm
    while (count < n) {
        int found = 0;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int canRun = 1;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        canRun = 0;
                        break;
                    }
                }
                // we have enough resources
                if (canRun) {
                    // simulate allocation release
                    for (int j = 0; j < m; j++) {
                        avail[j] += alloc[i][j];
                    }
                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found) {
            printf("system is not in a safe state.\n");
            return 0;
        }
    }

    printf("system is in a safe state.\nsafe sequence: ");
    for (int i = 0; i < n; i++) {
        printf("P%d ", safeSeq[i]);
    }
    printf("\n");
    
    free(safeSeq);
    return 0;
}