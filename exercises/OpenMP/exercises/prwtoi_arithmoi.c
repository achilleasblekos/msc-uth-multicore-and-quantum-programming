#include <stdio.h>
#include <omp.h>

int main() {
    int n, x, d, prime, counter1 = 0, counter2 = 0, counter3 = 0;

    printf("Enter n: ");
    scanf("%d", &n);

    // Μέτρηση χρόνου για κάθε στρατηγική χρονοπρογραμματισμού
    double t1,t2,t3,t4,t5,t6;

    // α) Χρήση `static` χρονοπρογραμματισμού
    t1 = omp_get_wtime();
    #pragma omp parallel for schedule(static) private(x, d, prime) reduction(+:counter1)
    for (x = 1; x <= n; x++) {
        prime = 0;
        for (d = 2; d <= x / 2; d++) {
            if (x % d == 0) {
                prime = 1;
                break;
            }
        }
        if (prime == 0 && x > 1) {
            counter1++;
        }
    }
    t2 = omp_get_wtime();
    printf("Static: Number of primes: %d, Time: %.6f seconds\n", counter1, t2 - t1);

    // β) Χρήση `dynamic` χρονοπρογραμματισμού
    t3 = omp_get_wtime();
    #pragma omp parallel for schedule(dynamic) private(x, d, prime) reduction(+:counter2)
    for (x = 1; x <= n; x++) {
        prime = 0;
        for (d = 2; d <= x / 2; d++) {
            if (x % d == 0) {
                prime = 1;
                break;
            }
        }
        if (prime == 0 && x > 1) {
            counter2++;
        }
    }
    t4 = omp_get_wtime();
    printf("Dynamic: Number of primes: %d, Time: %.6f seconds\n", counter2, t4 - t3);

    // γ) Χρήση `guided` χρονοπρογραμματισμού
    t5 = omp_get_wtime();
    #pragma omp parallel for schedule(guided) private(x, d, prime) reduction(+:counter3)
    for (x = 1; x <= n; x++) {
        prime = 0;
        for (d = 2; d <= x / 2; d++) {
            if (x % d == 0) {
                prime = 1;
                break;
            }
        }
        if (prime == 0 && x > 1) {
            counter3++;
        }
    }
    t6 = omp_get_wtime();
    printf("Guided: Number of primes: %d, Time: %.6f seconds\n", counter3, t6 - t5);

    return 0;

    // Enter n: 10
    // Static: Number of primes: 4, Time: 0.003000 seconds
    // Dynamic: Number of primes: 4, Time: 0.000000 seconds
    // Guided: Number of primes: 4, Time: 0.000000 seconds

    // Enter n: 1000
    // Static: Number of primes: 168, Time: 0.003000 seconds
    // Dynamic: Number of primes: 168, Time: 0.000000 seconds
    // Guided: Number of primes: 168, Time: 0.000000 seconds

    // Enter n: 10000
    // Static: Number of primes: 1229, Time: 0.003000 seconds
    // Dynamic: Number of primes: 1229, Time: 0.002000 seconds
    // Guided: Number of primes: 1229, Time: 0.001000 seconds

    // Enter n: 100000
    // Static: Number of primes: 9592, Time: 0.140000 seconds
    // Dynamic: Number of primes: 9592, Time: 0.092000 seconds
    // Guided: Number of primes: 9592, Time: 0.099000 seconds

}
