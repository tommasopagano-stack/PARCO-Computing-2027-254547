#include "graph.h"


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

void CSR_init (CSR *csr, int Nodes, int Edges /*, int rowN, int colN*/) {
	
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

// assuming square matrix and dense indexing
CSR* TsqCSR (CSR *A) {	// A: source
	
	CSR *T = (CSR*)malloc(sizeof(T));	// T: ans, A^T
	T->nnz = A->nnz;
	T->R = A->R;		// assuming A squared
	
	// otherwise needed a forward pass onto A->cols to find the max value: C
	// initialise T->index to be size C
	// then again the forward pass onto A->cols to counto how many occurrences of each node as destination

	T->index = (int*)malloc( sizeof(int) *(A->R +1) ); 	// still assuming A squared

	for (int i = 0; i < A->nnz; ++i) {
		T->index[A->cols[i] +1]++;
	}

	T->index[0] = 0;
	for (int i = 1; i <= T->R; ++i) {
		T->index[i] += T->index[i -1];
	}

	// now it's only left to pass A->index again and to put every index as a nnz col in T 
	// for each nnz col it has in A

	// this means:
	// iterate through A->index: for each i visit it's adj subarray in A->cols
	// Add as the last element of T->cols i for each adj
	
	// ~> keeping an index saying "the last insertion was here" for each subarray in T->cols
	// 	~> this will be an array of indexes called I
		
	T->cols = (int*)malloc(sizeof(int) * T->nnz);
	T->values = (int*)malloc(sizeof(int) * T->nnz);

	int *I = (int*)malloc(sizeof(int) * T->R);	// array of indices, for insertion in T->cols

	// initially the insertion starts at the starting position of each subarray:
	// exactly T->index[adj]
	memcpy(I, T->index, sizeof(int) * T->R);	// dest, source, n Bytes

	int start, end;
	// i: destination ind in A->index
	// j: source ind in A->cols
	for (int i = 0; i < A->R; ++i) {	// T->C

		start = A->index[i];
		end = A->index[i +1];
		
		int src, pos; 
		for (int j = start; j < end; ++j) {
			
			src = A->cols[j];	// columns of A become rows of T (src: source for the dir. edge)
			// dst = i;		// vice-versa for rows of A (dst: destination for the dir. edge)
			pos = I[src]++;		// fetching the starting pos of the col of A in T's index

			T->cols[pos] = i;	// effectively putting rows as dest. in T's edges

			T->values[pos] = A->values[j]; 
		}
	}

	return T;
}


void printCSR(CSR *A) {

	printf("index:\n");
	for (int i = 0; i <= A->R; ++i) {
		printf("[%d]", A->index[i]);
	}

	printf("\ncols:\n");
	for (int i = 0; i < A->nnz; ++i) {
		printf("[%d]", A->cols[i]);
	}
	 
	printf("\nvalues:\n");
	for (int i = 0; i < A->nnz; ++i) {
		printf("[%d]", A->values[i]);
	}

	printf("\n");
}


// A, B: soruce 1 and 2, returning ans
// assuming squared
// they are taken as they are, transposition is performed inside automatically
CSR* SPGEMM(CSR *A, CSR *B) {

	// assuming squared
	if (A->R != B->R) {
		perror("Err multiplying squared matrices of different sizes\n");
		return NULL;
	}

	CSR *BT = (CSR*)malloc(sizeof(CSR));
	BT = TsqCSR(B);

	CSR *C = (CSR*)malloc(sizeof(CSR));
	
	C->R = A->R;
	C->index = (int*)malloc(sizeof(int) * (A->R +1));
	// how long should C->cols and C->values be?
	// nnz will only be discovered when multiplying 

	// for now i'll just ask realloc for A->R ^2 cells and then i'll shrink
	C->cols = (int*)malloc(sizeof(int) * A->R * A->R);	
	C->values = (int*)malloc(sizeof(int) * A->R * A->R);	
	
	int a, aend;
	int b, bend;
	int sum, nnz = 0;

	C->index[0] = 0;
	for (int i = 0; i < A->R; ++i) {	

		for (int j = 0; j < BT->R; ++j) {
		
			a = A->index[i];
			aend = A->index[i +1];

			b = BT->index[j];
			bend = BT->index[j +1];

			sum = 0;

			while (a < aend && b < bend) {
				if (A->cols[a] < BT->cols[b]) {
					++a;
				}
				else if (A->cols[a] > BT->cols[b]) {
					++b;
				}
				else {
					sum += A->values[a] * BT->values[b];
					++a;
					++b;
				}
			}

			if (sum != 0) {

				C->cols[nnz] = j;
				C->values[nnz] = sum;

				nnz++;
			}

			// printf("looping\n");
		}
		
		C->index[i +1] = nnz;
	}

	C->cols = realloc(C->cols, sizeof(int) * nnz);

	free(BT);

	return C;
	
}
