#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int *argc, char **argv)
{
   int omp_get_thread_num(); // myid
   int P; // synolo diergasiwn
   int omp_get_num_threads(); // synolo threads
   int N, i; // gia to for loop
   int *A; // moniastatos pinakas
   int sum; // athroisma stoixeiwn pinaka

   printf("\n N = ");
   scanf("%d", &N);

   A = malloc(N*sizeof(int));
   for (i=0; i<N; i++) {
      A[i] = rand() % 10; printf("%d = %d, ", i, A[i]); }

   # pragma omp parallel for reduction(+:sum)
      for (i=0; i<N; i++)
         sum += A[i];      

   printf("\n\nAthroisma = %d\n\n", sum);
   return 0;
}
