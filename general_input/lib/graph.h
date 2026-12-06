#ifndef __GRAPH_H__
#define __GRAPH_H__

#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort

typedef struct edge {
	unsigned int first;
	unsigned int second;
} edge;

typedef struct CSR {
	int rowN;	// (index size) -1
	int colN;	// very hard to figure out otherwise
	int *index;	// row pointer:		edge from here
	int *cols;	// column pointer	edge to here
} CSR;

void CSR_init (CSR *csr, int Nodes, int Edges, int rowN, int colN);

void get_N_and_E(FILE* f, int *N, int *E);
// void get_edge_list (FILE *f, int E, edge* edges);

// A: source, returned dest
CSR* CSR_Tpose (CSR *A);

// A: scr1, B: src2, C: dest
void SPGEMM(CSR *A, CSR *B, CSR *C);

#endif

