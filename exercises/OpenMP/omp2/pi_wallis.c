#include <stdio.h>
#include <omp.h>

int main(int argc, char **argv) {
   int rank, size;
   long int i;
   int cores;
   int N; 
   double mypi=1.;
   double t1, t2;
   
   printf("\nCores= ");
   scanf("%d", &cores);
   printf("\nN= ");
   scanf("%d", &N);
   
   omp_set_num_threads(cores);
   t1 = omp_get_wtime();
   #pragma omp parallel for reduction(* : mypi)
      for (i=1; i<=N; i++)
         mypi *= (double) (4 * i * i) / (double) (4 * i * i - 1);
   mypi *= 2;
   t2 = omp_get_wtime();
   printf("\n\nmy pi = %.8f, time-->%.8f\n", mypi,t2-t1); 
   
   return 0;
}