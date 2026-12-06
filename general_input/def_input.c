#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort, bsearch

#include<string.h>
#include "lib/graph.h"


int comp_int (const void *a, const void *b);
int comp_edges (const void *a, const void *b);

int main (int argc, char **argv) {	

	if (argc != 2) {
		perror("usage: <input.txt>");
		return 1;
	}

	int N, E;				// Nodes, and Edges count
	FILE* f = fopen(argv[1], "r");		// for now no checks whatsoever on the input
	if (f == NULL) {
		perror("error in opening the file\n");
		return 1;
	}

	get_N_and_E(f, &N, &E);	
	// now the file pointer points exactly to the beginning of the edge list
	
	printf("Nodes: %d\nEdges: %d\n", N, E);		// debug

	// making an array of edges
	edge *edges = (edge*)malloc(sizeof(edge) * E);

	int *red_nodes = (int*)malloc(sizeof(int) * 2*E);	// redundant nodes
	int *map = (int*)malloc(sizeof(int) *N);

	int u, v;

	for (int i = 0; i < E; ++i) {
		fscanf(f, "%d\t%d\n", &u, &v);

		edges[i].first = u;
		red_nodes[2 * i] = u;

		edges[i].second = v;
		red_nodes[2 * i +1] = v;
	}	
	

	qsort(red_nodes, 2*E, sizeof(int), comp_int);

	int i = 0;
	for (int j = 0; j < N; ++j) {
		map[j] = red_nodes[i];

		while ( i < 2*E && red_nodes[i] == map[j] ) { 
			++i; 
		}
	}

	
	CSR csr;
	CSR_init(&csr, N, E, N, N);	// this new parameters are not that comfortable

	qsort(edges, E, sizeof(edge), comp_edges);

	// debug for edges order: CSR
	/*
	for (int i = 0; i < E; ++i) {
		printf("%d -> %d\n", edges[i].first, edges[i].second);
	}
	*/

	// it doesn't work but the idea it's this

	csr.index[0] = 0;
	int *pos;	// work pointer that stores the index of a node when searched for in map:
			// csr.cols[j] = map^(-1)[ edges[i].second ];

	int j = 0;	// index traversing edges
	for (int i = 0; i < N; ++i) { 

		while ( edges[j].first == map[i] ) {
		
			// it's guaranteed that we find it
			pos = bsearch( &(edges[j].second), map, N, sizeof(int), comp_int );
			// printf("node %d, edge %d: %d\n", i, j, *pos);	// debug

			csr.cols[j] = (int)(pos - map);	// the scaling factor is handled automatically by the compiler based on the pointer type
			// *pos = map[i] <~> pos = map + i * sizeof(int) <~> i = (pos - map) / sizeof(int)

			++j;
		}

		csr.index[i +1] = j;
	}

	// final CSR debug
	
	printf("\nCSR:\n");
	printf("index:\n");
	for (int i = 0; i <= N; ++i) {
		printf("[%d]", csr.index[i]);
	}

	printf("\ncols:\n");
	for (int i = 0; i < E; ++i) {
		printf("[%d]", csr.cols[i]);
	}

	printf("\n");

	CSR *T;

	T = CSR_Tpose(&csr);


	printf("\nTransposed:\n");
	printf("index length: %d\n", T->rowN);
	printf("cols length: %d\n", T->index[T->rowN]);

	for (int i = 0; i <= T->rowN; ++i) {
		printf("[%d]", T->index[i]);
	}

	printf("\ncols:\n");
	printf("T->index[T->rowN] = %d\n", T->index[T->rowN]);

	for (int i = 0; i < T->index[T->rowN]; ++i) {
		printf("[%d]", T->cols[i]);
	}

	printf("\n");

		
	return 0;
}


int comp_int (const void *A, const void *B) {
	return ( *(int *)A - *(int *)B );
}

int comp_edges (const void *a, const void *b) {
	const edge *A = a;
	const edge *B = b;

	int diff = A->first - B->first;

	if (diff !=  0) {
		return diff;
	}
	else {
		return (A->second - B->second);
	}
}

