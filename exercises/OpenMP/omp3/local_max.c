// Local maxima, dimension=1, window=w
#include <stdio.h>
#include <omp.h>
#include <stdlib.h>

int main(int argc, char **argv) {
	int *A,*B, *C;
	int N, i,j,w,megisto;
	double t1,t2,t3;

	printf("Input N: ");
	scanf("%d",&N);
	printf("Window w:");
	scanf("%d",&w);
	A = malloc(N*sizeof(int));
	B = malloc(N*sizeof(int));
	C = malloc(N*sizeof(int));
	for (i=0;i<N;i++){
		A[i] = rand() % 10;
		B[i] = 0;
		// printf("%3d", A[i]);
	}
	t1 = omp_get_wtime();
	for (i=w; i<N-w;i++){
		megisto = 1; // just a flag
		for (j=i-w;j<i;j++){ //left
			if (A[j] >= A[i])
				megisto = 0;
		}
		for (j=i+1;j<=i+w;j++){ //right
			if (A[j] >= A[i])
				megisto = 0;
		}
		if (megisto == 1){ //it is a local maximum
			B[i] = A[i];
		}
	}
	t2 = omp_get_wtime();
	
	#pragma omp parallel for private(megisto, j)
	for (i=w; i<N-w;i++){
		megisto = 1;
		for (j=i-w;j<i;j++){ //left
			if (A[j] >= A[i])
				megisto = 0;
		}
		for (j=i+1;j<=i+w;j++){ //right
			if (A[j] >= A[i])
				megisto = 0;
		}
		if (megisto == 1){
			C[i] = A[i];
		}
	}
	t3 = omp_get_wtime();
	
	// printf("\n\n");
	// for (i=0;i<N;i++){
	// 	if (B[i] == 0)
	// 		printf("-- ");
	// 	else
	// 		printf("%3d",B[i]);
	// }
	// printf("\n\n");
	// for (i=0;i<N;i++){
	// 	if (C[i] == 0)
	// 		printf("-- ");
	// 	else
	// 		printf("%3d",C[i]);
	// }
	printf("\nSequential: %.6f, parallel: %.6f\n\n", t2-t1, t3-t2);
}