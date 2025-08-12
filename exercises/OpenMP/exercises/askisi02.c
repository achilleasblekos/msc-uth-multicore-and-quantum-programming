#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int N, i;
    int *A;
    int sum = 0;
    double t1, t2, t3;

    printf("Dwse to megethos toy pinaka: ");
    scanf("%d", &N);

    
    A = (int*) malloc(N * sizeof(int));

    for (i = 0; i < N; i++) {
        A[i] = rand() % 1000000; 
    }
    t1 = omp_get_wtime();
    for (i = 0; i < N; i++) {
        sum += A[i];
    }
    t2 = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (i = 0; i < N; i++) {
        sum += A[i];
    }
    t3 = omp_get_wtime();
    printf("\nSequential: %.6f, parallel: %.6f\n\n", t2-t1, t3-t2);
    return 0;

    // N = 100.000.000
    // Sequential: 0.195000, parallel: 0.025000
    // epitaxinsi = 0.195/0.025 = 7.8
    // apodosi = 0.195/ (12*0.025) = 0.65
}
