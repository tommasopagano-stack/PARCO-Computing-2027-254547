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

// f: file where to fetch the edges from; E: edge count; edge* edges: array where to save edges
void get_edge_list (FILE *f, int E, edge* edges) {
	
	for (int i = 0; i < E; ++i) {
		fscanf(f, "%d\t%d\n", &(edges[i].first), &(edges[i].second) );
	}
}


void CSR_init (CSR *csr, int Nodes, int Edges) {
	csr->rows = (int*)malloc(sizeof(int) * Nodes);
	csr->cols = (int*)malloc(sizeof(int) * Edges);
}

