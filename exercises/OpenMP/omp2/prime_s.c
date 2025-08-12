#include <stdio.h>
#include <omp.h>
#include <math.h>

int main() {
   int rank, size;
   int counter=0;
   int i, n;
   double ta, tt;
   int cpus;
   int x, d, prime;
   
   printf("\nn=");
   scanf("%d", &n);
   printf("\nNumber of cpus=");
   scanf("%d", &cpus);
   ta = omp_get_wtime();
   
   #pragma omp parallel for reduction(+:counter) private(prime,d) schedule(dynamic) num_threads(cpus)
   for (x=1; x<=n; x++) {
      prime=0;
      for (d=2; d<=x/2; d++)
         if (x%d==0)
            prime=1;
      if (prime==0)
         counter++;
   }   
   tt = omp_get_wtime();   
   printf("\nNumber of prime=%d\n", counter);
   printf("\n\ntime = %.6f\n", tt-ta);
   return 0;
}
   
