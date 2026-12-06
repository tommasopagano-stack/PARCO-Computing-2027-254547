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

	

	// debug for remapping
	/*
	for (int i = 0; i < N; ++i) {
		printf("%d -> %d\n", map[i], i);
	}
	*/

	// since here remapping works correctly, all nodes found
	
	CSR csr;
	CSR_init(&csr, N, E);

	qsort(edges, E, sizeof(edge), comp_edges);	// asc order according to comp_edges(): below

	// debug for edges order: CSR
	/*
	for (int i = 0; i < E; ++i) {
		printf("%d -> %d\n", edges[i].first, edges[i].second);
	}
	*/

	// it doesn't work but the idea it's this

	csr.rows[0] = 0;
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

		csr.rows[i +1] = j;
	}

	// final CSR debug
	
	printf("\nCSR:\n");
	printf("rows:\n");
	for (int i = 0; i <= N; ++i) {
		printf("[%d]", csr.rows[i]);
	}

	printf("\ncols:\n");
	for (int i = 0; i < E; ++i) {
		printf("[%d]", csr.cols[i]);
	}

	printf("\n");
	

	/*
	a lot is going on in this for, let's break it down:
	-> j is a counter pointing at the current cell in the edges vector
	-> i is also a counter keeping track of how many nodes apper as the first elements of any chuck of edges
		~> it will become our row counter
		~> keeps track of all the nodes that have outer degree > 0 or equivalently non zero rows
	
	-> the whole for searches for each chuck of edges all starting with the same node 
		(all involving that node since the edges array is sorted)
	
		-> this means that for each node i want to write down the folloing things
		I) its index / row number: i
		II) its label: csr.values[i] = curr_node;
		III) at which index does its adjacency list start from: j

	-> this loop wuold have been much easier if nodes didn't have a label, because that way it wuold have been
		immediate to spot which node had an empty row.
		although this way it's needed to remap each node to a row number (i) from 0 o N-1 to know which
		node has an empty row.

	-> to do so it's necessary to look for nodes that appear only as second elements of edges.
		but by the way this involves searching for each second element's label in the list of currently 
		found ones to evaluate which node it's missing

		our sorted edges array helps us here since we know for sure that if we have processed a node which
		label is n, and we want to know if a node which label is m (<n) was already seen, we could just 
		look for labels before n, without having to search through the whole edges array every time

		although this seach can cost us up to Elog(N)

		-> bsearch is a very fitting function here since it's already included in stdlib.h and requires a
	       	compare function that we have already implemented for qsort

			-> although to search in an array it requires to know its length
			-> fortunately we know that at any moment we've seen exactly i nodes
	*/
		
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

