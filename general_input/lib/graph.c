#include "graph.h"

/*
void get_N_and_E(FILE* f, int *N, int* E) {

	char* buff = (char *)malloc(sizeof(char) * 128);

	// each input file has the same pattern: two disclaimers anticipated by # ~> not useful, discarded
	fgets(buff, 128, f);
	// printf("%s", buff);
	
	fgets(buff, 128, f);
	// printf("%s", buff);
	
	// one line is exactly: # Nodes: N Edges: E ~> our focus
	fscanf(f, "# Nodes: %d Edges: %d\n", N, E);	// this last \n is fundamental to make the fpointer move to the following line

	// and finally: # FromNodeId    ToNodeId ~> also to be descarded
	fgets(buff, 128, f);
	// printf("%s", buff);


	free(buff);
}
*/

// f: file where to fetch the edges from; E: edge count; edge* edges: array where to save edges
// void get_edge_list (FILE *f, int E, edge* edges) {}


void CSR_init (CSR *csr, int Nodes, int Edges /*, int rowN, int colN*/) {

	// csr->rowN = rowN;
	// csr->colN = colN;
	
	csr->R = Nodes;
	csr->nnz = Edges;

	csr->index = (int*)malloc(sizeof(int) * (Nodes +1));
	csr->cols = (int*)malloc(sizeof(int) * Edges);
	csr->values = (int*)malloc(sizeof(int) * Edges);

}

int* SpMV(CSR *A, int *v) {
	
	int start, end;
	int sum;

	int *y = (int*)malloc(sizeof(int) * A->R );
	
	for (int i = 0; i < A->R; ++i) {
		
		sum = 0;
		start = A->index[i];
		end = A->index[i +1];

		for (int j = start; j < end; ++j) {
			sum += A->values[j] * v[A->cols[j]];
		}

		y[i] = sum;
	}

	return y;

}

/*
// A: source, returned dest
// (already remapped being a CSR)
CSR* CSR_Tpose (CSR *A) {
	int R = A->rowN;
	int C = A->colN;

	printf("A->index[R] = %d\n", A->index[R]);

	CSR* B = (CSR*)malloc(sizeof(CSR));

	B->rowN = C;
	B->colN = R;

	B->index = (int*)malloc(sizeof(int) * (C +1));
	B->cols = (int*)malloc(sizeof(int) * A->index[R]);


	B->index[0] = 0;
	
	int nnz = A->index[R];	// size of A->cols: number of non zeroes

	// each landing node appears exactly once in A->cols for each time a starting node lands on it
	for (int i = 0; i < nnz; ++i) {	
		B->index[A->cols[i]]++;
	}

	// now prefix-sum
	for (int i = 1; i < nnz; ++i) {
		B-index[i] += B->index[i -1];
	}

	

	return B;
}
*/
/*
// A: scr1, B: src2, C: dest
void SPGEMM(CSR *A, CSR *B, CSR *C) {
	
	if (A->rowN != B->colN) {
		perror("Not left conformable\n");
		return;
	}

	// B's transposition

	int count = 0;
	C.index[0] = 0;	

	// it seems too hard to make it general:
	// i have to know both row and column numbers of both
	// i have to transpose B where B is a CSR not a comfortable matrix
	// i 
}
*/
