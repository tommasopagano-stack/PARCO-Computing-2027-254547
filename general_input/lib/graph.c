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


// Gustanvson's HALFPERM
// from A a CSR and P a permutation matrix it returns AT * PT = (PA)T with column indices automatically sorted
// CSR A <~> CSC AT then ...
void sort_CSR (CSR *A) {
		
	// as the count array in counting sort this array stores the number of occurrence of each column index of
	// being nz in A
	int *col_cnt = (int*)calloc(A->C +1, sizeof(int));	// all initialized to 0
								// AT->index

	// 1. by default: col_cnt[0] = 0
	// 2. i can just ++ here
	for (int j = 0; j < A->nnz; ++j) {
		col_cnt[A->cols[j] +1]++;
	}

	for (int j = 1; j <= A->R; ++j) {
		col_cnt[j] += col_cnt[j -1];
	}	

	
	// now making a temporary AT
	int dim = (A->R > A->C) ? A->R : A->C;	// because I will be reused later

	int *I = (int*)malloc(sizeof(int) * dim);		// working AT->index 
								// can be used as an array of indices
	int *tmp_cols = (int*)malloc(sizeof(int) * A->nnz);	// AT->cols
	int *tmp_values = (int*)malloc(sizeof(int) * A->nnz);	// AT->values

	memcpy(I, col_cnt, sizeof(int) * A->C);

	// transposing A in cols and values
	for (int i = 0; i < A->R; ++i) {
		for (int j = A->index[i]; j < A->index[i +1]; ++j) {	// for each nz el
			int k = A->cols[j];	// get its col index
			
			int dest = I[k]++;	// then use it as key to get its pos in tmp_cols
			tmp_cols[dest] = i;
			tmp_values[dest] = A->values[j];	// save in the same pos (but in tmp_values)
								// the corresponding value the pair had in A
		}
	}

	// now:
	// 		{ col_cnt[]
	// AT CSR =	{ tmp_cols[]
	// 		{ tmp_values[]

	// ok, then we can repeat the whole process onto AT, copying the result onto A to get it sorted
	
	// coicidentally prefixed sum col_cnt[] of AT is A->index, since AT->cols <~> A->index
	memcpy(I, A->index, sizeof(int) * A->R);	// this was why I needed to be max(A->R, A->C)

	for (int k = 0; k < A->C; ++k) {

		for (int j = col_cnt[k]; j < col_cnt[k +1]; ++j) {	// for each nz el of tmp_cols

			int i = tmp_cols[j];	// get its col index
			int dest = I[i]++;	// the use it as key to get its pos in A->cols

			// place it back in A
			A->cols[dest] = k;
			A->values[dest] = tmp_values[j];
		}
	}

	free(col_cnt);
	free(I);
	free(tmp_cols);
	free(tmp_values);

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

	sort_CSR(C);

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
