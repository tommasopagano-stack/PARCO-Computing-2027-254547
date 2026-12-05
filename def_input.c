#include<stdio.h>	// files, input and outputs
#include<stdlib.h>	// malloc, qsort

#include<string.h>


typedef struct edge {
	unsigned int first;
	unsigned int second;	
} edge;

typedef struct CSR {
	int *index;	// row pointer:		edge from here
	int *edges;	// column pointer	edge to here
	int *values;	// value within the cell[row][col], by default true
} CSR;

void CSR_init (int Nodes, int Egdes);

void get_N_and_E(FILE* f, int *N, int *E);
void get_edge_list (FILE *f, int E, edge* edges);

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

	get_N_and_E(f, &N, &E);			// all functions bodies are below
	// now the file pointer points exactly to the beginning of the edge list
	
	printf("Nodes: %d\nEdges: %d\n", N, E);

	// making an array of edges
	edge *edges = (edge*)malloc(sizeof(edge) * E);
	
	get_edge_list(f, E, edges);

	for (int i = 0; i < 10; ++i) {
		printf("%d\t%d\n", edges[i].first, edges[i].second);
	}
	

	// is it possible to make the CSR directly from here?
	// yes if we build 

	qsort(edges, E, sizeof(edge), compare);	// asc order according to compare(): below

	printf("\nbeautifully *sorted*:\n");	
	for (int i = 0; i < 10; ++i) {
		printf("%d\t%d\n", edges[i].first, edges[i].second);
	}


	CSR csr;
	CSR_init(&csr, N, E);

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
	
	/*
	char* buff = (char *)malloc(sizeof(char) * 128);

	// input elaboration
	bool **M = (bool**)malloc(sizeof(bool*) * N);	// actual adj matrix

	for (int i = 0; i < N; ++i) {			// init M in heap
		M[i] = (bool*)malloc(sizeof(bool) * N);
	}

	
	int src, dst;
	for (int i = 0; i < E; ++i) {			// silly input for M, just crossing adjs
		
		if (fgets(buff, 64, f) == NULL) {
			perror("Error in reading input.txt\n");
		}
		else {
			src = atoi(strtok(buff, " \0"));
			dst = atoi(strtok(NULL, " \0"));
			M[src][dst] = true;
		}
	}

	// conversion to CSR

	int *CSR_index = (int*)malloc(sizeof(int) * N);
	int *CSR_els = (int*)malloc(sizeof(int) * E);

	int count = 0;
	for (int i = 0; i < N; ++i) {
		CSR_index[i] = count;

		for (int j = 0; j < N; ++j) {
			if(M[i][j]) {
				CSR_els[count++] = j;
			}
		}
	}

	// print to stdout

	printf("\nMatrix:\n");
	for (int i = 0; i < N; ++i) {	
		for (int j = 0; j < N; ++j) {
			if (M[i][j]) {
				printf("[%c]", 'x');
			}
			else {
				printf("[%c]", 'o');

			}
		}

		printf("\n");
	}

	printf("\nCSR:\n");
	printf("index:\t\t");
	for (int i = 0; i < N; ++i) {
		printf("[%d]", CSR_index[i]);
	}

	printf("\nelements:\t");
	for (int i = 0; i < E; ++i) {
		printf("[%d]", CSR_els[i]);
	}

	printf("\n");

	*/
	
	return 0;
}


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

// f: file where to fetch the edges from; E: edge count; edge* edges: array where to save edges
void get_edge_list (FILE *f, int E, edge* edges) {
	
	for (int i = 0; i < E; ++i) {
		fscanf(f, "%d\t%d\n", &(edges[i].first), &(edges[i].second) );
	}
}


int compare (const void *a, const void *b) {
	const edge *A = a;
	const edge *B = b;

	int diff = A->first > B->first

	if (diff !=  0) {
		return diff;
	}
	else {
		return (A->second - B->second);
	}
}


void CSR_init (CSR *M, int Nodes, int Egdes) {
	M->index = (int*)malloc(sizeof(int) * Nodes);
	M->edges = (int*)malloc(sizeof(int) * Edges);
	M->values = (int*)malloc(sizeof(int) * Edges);
}

