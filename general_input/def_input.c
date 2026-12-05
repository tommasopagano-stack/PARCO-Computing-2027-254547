#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort

#include<string.h>
#include "lib/graph.h"

int compare (const void *a, const void *b);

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
	
	printf("Nodes: %d\nEdges: %d\n", N, E);

	// making an array of edges
	edge *edges = (edge*)malloc(sizeof(edge) * E);
	
	get_edge_list(f, E, edges);

	for (int i = 0; i < 10; ++i) {
		printf("%d\t%d\n", edges[i].first, edges[i].second);
	}
	

	qsort(edges, E, sizeof(edge), compare);	// asc order according to compare(): below

	printf("\nbeautifully *sorted*:\n");	
	for (int i = 0; i < 10; ++i) {
		printf("%d\t%d\n", edges[i].first, edges[i].second);
	}


	CSR csr;
	CSR_init(&csr, N, E);

	/*
	int j = 0;	// current position in the edge array
	for (int i = 0; i < N; ++i) {	// current row pointer in the matrix

		int curr_node = edges[j].first;
		csr.index[i] = j;
		csr.values[i] = curr_node;

		while (edges[j].first == curr_node) {
			
			csr.edges[j] = edges[j];

			if ( edges[j] < curr_node ) {
				bsearch(edges[j], csr.values, i, sizeof(int), compare);
			}
		}
	}
	*/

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


int compare (const void *a, const void *b) {
	const edge *A = a;
	const edge *B = b;

	int diff = A->first > B->first;

	if (diff !=  0) {
		return diff;
	}
	else {
		return (A->second - B->second);
	}
}

