#include <stdio.h>
#include <omp.h>

int main(int argc, char **argv) {
   int rank, size;
   
   #pragma omp parallel private(rank)
   {
   	  rank = omp_get_thread_num(); 
   	  size = omp_get_num_threads();
      printf("Hello World! from cpu %d of total %d\n",rank, size);
   }
   return 0;
}