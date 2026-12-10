#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort, bsearch

#include<string.h>
#include "lib/graph.h"

int main (int argc, char **argv) {	

	if (argc != 2) {
		perror("usage: <input.txt>");
		return 1;
	}

	int R, nnz;				// Nodes, and Edges count
	FILE* f = fopen(argv[1], "r");		// for now no checks whatsoever on the input
	if (f == NULL) {
		perror("error in opening the file\n");
		return 1;
	}

	fscanf(f, "%d %d\n", &R, &nnz);
	// printf("R: %d\nnnz: %d\n", R, nnz);		// debug


	CSR *A = (CSR*)malloc(sizeof(CSR));
	CSR_init(A, R, nnz);

	for (int i = 0; i <= R; ++i) {
		fscanf(f, "%d", &(A->index[i]) );
	}
	
	for (int i = 0; i < nnz; ++i) {
		fscanf(f, "%d", &(A->cols[i]) );
	}

	for (int i = 0; i < nnz; ++i) {
		fscanf(f, "%d", &(A->values[i]) );
	}


	// print input CSR
	printf("A:\n");
	printCSR(A);	

	
	// taking the second matrix in input	

	fscanf(f, "%d %d\n", &R, &nnz);
	// printf("R: %d\nnnz: %d\n", R, nnz);		// debug


	CSR *B = (CSR*)malloc(sizeof(CSR));
	CSR_init(B, R, nnz);

	for (int i = 0; i <= R; ++i) {
		fscanf(f, "%d", &(B->index[i]) );
	}
	
	for (int i = 0; i < nnz; ++i) {
		fscanf(f, "%d", &(B->cols[i]) );
	}

	for (int i = 0; i < nnz; ++i) {
		fscanf(f, "%d", &(B->values[i]) );
	}

	fclose(f);


	// print input CSR
	printf("\nB:\n");
	printCSR(B);	

	
	CSR *C = SPGEMM(A, B);

	printf("\nC:\n");
	printCSR(C);

	free_CSR(A);
	free_CSR(B);
	free_CSR(C);

			
	return 0;
}
