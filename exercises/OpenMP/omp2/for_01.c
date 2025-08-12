#include <stdio.h>
#include <omp.h>

int main(int argc, char **argv) {
   int rank, size;
   int i;
   
   omp_set_num_threads(3);
   #pragma omp parallel private(rank)
   {
   	  rank = omp_get_thread_num(); 
   	  size = omp_get_num_threads();
   	  #pragma omp for 
   	  for (i=1; i<=20; i++)
         printf("Rank:%d -- i = %d\n" ,rank, i);
   }
   return 0;
}