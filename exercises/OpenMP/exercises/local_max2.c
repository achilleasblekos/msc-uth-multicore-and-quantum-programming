#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char **argv) {
    int **A, **B, **C;
    int N, M, i, j, x, y, w, megisto;
    double t1, t2, t3;

    // Εισαγωγή διαστάσεων και παραθύρου
    printf("Input rows (N): ");
    scanf("%d", &N);
    printf("Input columns (M): ");
    scanf("%d", &M);
    printf("Window w: ");
    scanf("%d", &w);

    // Δέσμευση μνήμης για τους πίνακες
    A = malloc(N * sizeof(int *));
    B = malloc(N * sizeof(int *));
    C = malloc(N * sizeof(int *));
    for (i = 0; i < N; i++) {
        A[i] = malloc(M * sizeof(int));
        B[i] = malloc(M * sizeof(int));
        C[i] = malloc(M * sizeof(int));
    }

    // Αρχικοποίηση του πίνακα με τυχαίες τιμές
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = 0;
            C[i][j] = 0;
            // printf("%2d ", A[i][j]); // Προαιρετική εκτύπωση αρχικού πίνακα
        }
        // printf("\n");
    }

    // Υπολογισμός τοπικών μεγίστων σειριακά
    t1 = omp_get_wtime();
    for (i = w; i < N - w; i++) {
        for (j = w; j < M - w; j++) {
            megisto = 1; // Σημαία για τοπικό μέγιστο
            for (x = -w; x <= w; x++) {
                for (y = -w; y <= w; y++) {
                    if (x == 0 && y == 0) continue; // Αγνόηση της τρέχουσας θέσης
                    if (A[i + x][j + y] >= A[i][j]) {
                        megisto = 0;
                    }
                }
            }
            if (megisto == 1) {
                B[i][j] = A[i][j];
            }
        }
    }
    t2 = omp_get_wtime();

    // Υπολογισμός τοπικών μεγίστων παράλληλα
    #pragma omp parallel for collapse(2) private(megisto, x, y)
    for (i = w; i < N - w; i++) {
        for (j = w; j < M - w; j++) {
            megisto = 1; // Σημαία για τοπικό μέγιστο
            for (x = -w; x <= w; x++) {
                for (y = -w; y <= w; y++) {
                    if (x == 0 && y == 0) continue; // Αγνόηση της τρέχουσας θέσης
                    if (A[i + x][j + y] >= A[i][j]) {
                        megisto = 0;
                    }
                }
            }
            if (megisto == 1) {
                C[i][j] = A[i][j];
            }
        }
    }
    t3 = omp_get_wtime();

    // Εκτύπωση των αποτελεσμάτων
    printf("\nSequential: %.6f, parallel: %.6f\n\n", t2 - t1, t3 - t2);

    // // Προαιρετική εκτύπωση του πίνακα αποτελεσμάτων
    // /*
    // printf("Sequential results:\n");
    // for (i = 0; i < N; i++) {
    //     for (j = 0; j < M; j++) {
    //         if (B[i][j] == 0)
    //             printf("-- ");
    //         else
    //             printf("%2d ", B[i][j]);
    //     }
    //     printf("\n");
    // }

    // printf("\nParallel results:\n");
    // for (i = 0; i < N; i++) {
    //     for (j = 0; j < M; j++) {
    //         if (C[i][j] == 0)
    //             printf("-- ");
    //         else
    //             printf("%2d ", C[i][j]);
    //     }
    //     printf("\n");
    // }
    // // */

    return 0;

    // Xωρις collapse(2) στην for
    // Input rows (N): 1000
    // Input columns (M): 1000
    // Window w: 2

    // Sequential: 0.173000, parallel: 0.064000!!!!!!!!!!
    // epitaxinsi = 0.173/0.064 = 2.703125
    // apodosi = 0.173/ (12*0.064) = 0.2252


    //Με collapse(2) στην for
    // Input rows (N): 1000
    // Input columns (M): 1000
    // Window w: 2

    // Sequential: 0.173000, parallel: 0.027000!!!!!!!!!!!!
    // epitaxinsi = 0.173/0.027 = 6.407
    // apodosi = 0.173/ (12*0.027) = 0.5339
}
