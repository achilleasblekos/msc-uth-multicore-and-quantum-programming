#include <stdio.h>
#include <omp.h>

int main() {
    int n, i;
    double pi1,pi2 = 0.0;
    double t1, t2, t3;

    printf("Dwse to n: ");
    scanf("%d", &n);
    t1 = omp_get_wtime();
    for (i = 0; i < n; i++) {
        if (i % 2 == 0) {
            pi1 += 1.0 / (2 * i + 1);
        } else {
            pi1 -= 1.0 / (2 * i + 1);
        }
    }
    pi1 *= 4.0;
    t2 = omp_get_wtime();
    #pragma omp parallel for reduction(+:pi2)
    for (i = 0; i < n; i++) {
        if (i % 2 == 0) {
            pi2 += 1.0 / (2 * i + 1);
        } else {
            pi2 -= 1.0 / (2 * i + 1);
        }
    }
    pi2 *= 4.0;
    t3 = omp_get_wtime();
    printf("\nSequential: %.6f, parallel: %.6f\n\n", t2-t1, t3-t2);
    printf("H prosegkish tou pi1 me %d orous einai: %.15f\n", n, pi1);
    printf("H prosegkish tou pi2 me %d orous einai: %.15f\n", n, pi2);

    return 0;


    // Dwse to n: 100
    // Sequential: 0.000000, parallel: 0.003000
    // H prosegkish tou pi1 me 100 orous einai: 3.131592903558554
    // H prosegkish tou pi2 me 100 orous einai: 3.131592903558553


    // Dwse to n: 1000000000

    // Sequential: 2.296000, parallel: 0.359000

    // H prosegkish tou pi1 me 1000000000 orous einai: 3.141592652588050
    // H prosegkish tou pi2 me 1000000000 orous einai: 3.141592652589797
}
