#ifndef __GRAPH_H__
#define __GRAPH_H__

#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort

typedef struct edge {
	unsigned int first;
	unsigned int second;
} edge;

typedef struct CSR {

	// these two make more sense than R and C but may still be redundant
		// even though being just two integers more they should not be influent
	int R;
	int nnz;

	int *index;	// row pointer:		edge from here
	int *cols;	// column pointer	edge to here
	int *values;	// holding the values
} CSR;

void CSR_init (CSR *csr, int Nodes, int Edges);

void get_N_and_E(FILE* f, int *N, int *E);
// void get_edge_list (FILE *f, int E, edge* edges);

// A: source, returned dest
// CSR* CSR_Tpose (CSR *A);

int* SpMV(CSR *A, int *v);

// A: scr1, B: src2, C: dest
// SPGEMM(CSR *A, CSR *B, CSR *C);

#endif

