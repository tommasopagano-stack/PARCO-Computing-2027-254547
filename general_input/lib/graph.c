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

// Adj CSR will always be squared
void CSR_init (CSR *csr, int Nodes, int Edges /*, int rowN, int colN*/) {
	
	csr->R = Nodes;
	csr->C = Nodes;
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
// Gustanvson's HALFPERM
CSR* HALFPERM (CSR *A, int *p) {	// A: source
	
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
*/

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


// Gustavson's SpGEMM
// note: unfortunately natively this algorithm inserts col values in C as they're found row by row in B
// this is why in the end it requires to sort the CSR using HALFPERM
CSR* SPGEMM(CSR *A, CSR *B)  {
	CSR *C = (CSR*)malloc(sizeof(CSR));
	
	C->R = A->R;
	C->C = B->C;
	C->index = (int*)malloc(sizeof(int) * (A->R +1));

	// how big to initialize C->cols?
	// using Gustavsons' xb[] to calculate exactly C->nnz: ip
			
	// for every row of C xb will store the position of nz els
	int *xb = (int*)malloc(sizeof(int) * B->C);	// int (instead of bool): recycle for later

	// initializing it to 0 with calloc would have not sufficed, i starts at 0
	for (int i = 0; i < B->C; ++i) {
		xb[i] = -1;
	}

	int ip = 0, v = 0, k = 0;
	for (int i = 0; i < A->R; ++i) {	// for every row of A = every row of C

		for (int vp = A->index[i]; vp < A->index[i +1]; ++vp) { // exec total: A->nnz
			v = A->cols[vp];

			for (int kp = B->index[v]; kp < B->index[v +1]; ++kp) {	// exec total A->nnz * B->R	
				k = B->cols[kp];

				if (xb[k] != i) { // using i instead of a true spares us to reset for every row
					// C->cols[ip] = k;
					++ip;			// it'll hold nnz
					xb[k] = i;
				}
			}
		}	

		// C->index[i] = ip;	// we could already tell both how many nnz and where they are
					// although we haven't even initialized C->cols so we just write down
					// ip == C->nnz and all indices
	}

	C->cols = (int *)malloc(sizeof(int) *ip);	// precise memory allocation, this is terrific	
	C->values = (int *)malloc(sizeof(int) *ip);
	C->nnz = ip;

	printf("\nC->nnz : %d\n", C->nnz);

	// since here it works fine

	// here unfortunately xb needs to be reset:
	// some elements set in early rows of the previous loop could interfere with this new one

	for (int i = 0; i < B->C; ++i) {	// just to be sure
		xb[i] = -1;
	}

	// this allows for a batch update of whole rows of C
	int *x = (int*)malloc(sizeof(int) * B->C);

	int j;
	ip = 0;

	C->index[0] = 0;

	for (int i = 0; i < A->R; ++i) {	// for every row of A

		for (int jp = A->index[i]; jp < A->index[i +1]; ++jp) {	// search for the pos of nz els
			j = A->cols[jp];

			// if B has nz els in the corresp row mark it in xb
			// and accumulate the result of the coumn in x
			for (int kp = B->index[j]; kp < B->index[j +1]; ++kp) {	
				k = B->cols[kp];

				// this is the reason why this algo gives values in unsorted order
				if (xb[k] != i) {
					C->cols[ip] = k;	// nz are inserted in discover order
					++ip;

					xb[k] = i;
					x[k] = A->values[jp] * B->values[kp];
				}
				else {
					x[k] += A->values[jp] * B->values[kp];
				}
			}
	
		}

		// once a whole row of C got calculated in x[], batch update it in C
		for (int vp = C->index[i]; vp < ip; ++vp) {
			v = C->cols[vp];
			C->values[vp] = x[v];
		}

		C->index[i +1] = ip;

	}

	free(xb);
	free(x);

	// C = HALFPERM(C, v);

	return C;

}


void free_CSR(CSR *A) {

	if (A == NULL) {
		return;
	}

	free(A->index);
	free(A->cols);
	free(A->values);

	A->R = 0;
	A->C = 0;
	A->nnz = 0;

	free(A);
}
