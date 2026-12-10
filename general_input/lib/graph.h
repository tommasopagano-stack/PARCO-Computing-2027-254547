#ifndef __GRAPH_H__
#define __GRAPH_H__

#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort

#include<string.h>	// memcpy

typedef struct edge {
	unsigned int first;
	unsigned int second;
} edge;

typedef struct CSR {

	// these two make more sense than R and C but may still be redundant
		// even though being just two integers more they should not be influent
	int R;
	int C;
	int nnz;

	int *index;	// row pointer:		edge from here
	int *cols;	// column pointer	edge to here
	int *values;	// holding the values
} CSR;

void CSR_init (CSR *csr, int Nodes, int Edges);

void get_N_and_E(FILE* f, int *N, int *E);

// A: source, returned dest
void sort_CSR (CSR *A);

int* SpMV(CSR *A, int *v);

void printCSR(CSR *A);

// A, B: soruce 1 and 2, returning ans
// they are taken as they are, transposition is performed inside automatically
CSR* SPGEMM(CSR *A, CSR *B);

void free_CSR(CSR *A);

#endif

