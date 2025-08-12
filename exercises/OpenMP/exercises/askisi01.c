#include <stdio.h>
#include <omp.h>
#include <stdlib.h>

int main(){
    float p = 3.14;
    int *A,i,N;
    float *B;
    printf("\n Dwse to N:");
    scanf("%d", &N);
    A = malloc(N * sizeof(int));
    B = malloc(N * sizeof(float));
    double t1, t2, t3;
    for (i = 0; i < N; i++)
    {
        A[i] = rand() % 1000;
    }
    t1 = omp_get_wtime();
    for (i = 0; i < N; i++)
    {
        B[i] = p * A[i];
    }
    t2 = omp_get_wtime();
    #pragma omp parallel for
    for (i = 0; i < N; i++)
    {
        B[i] = p * A[i];
    }
    t3 = omp_get_wtime();
    printf("\nSequential: %.6f, parallel: %.6f\n\n", t2-t1, t3-t2);
    return 0;
    
    // N = 100.000.000
    // Sequential: 0.234000, parallel: 0.040000
    // epitaxinsi = 0.234/0.04 = 5.85
    // apodosi = 0.234/ (12*0.04) = 0.4875
}