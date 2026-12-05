#include <stdio.h>
#include "vector.h"

int main (int argc, char **argv) {

	/*if (argc != 2) {
		printf("usage %s <input_size>\n", argv[0]);
		return 1;
	}*/

	FILE* f = fopen("input.txt", "r");
	char *buff = (char*)malloc(sizeof(char) * 64);

	fgets(buff, 64, f);

	int N = atoi(buff);

	vector *v = vector_init(NULL, N);


	for (int i = 0; i < N; ++i) {
		fgets(buff, 64, f);
		vector_push_back(v, atoi(buff));
	}

	for (int i = 0; i < v->size; ++i) {
		printf("[%d]", v->head[i]);
	}

	printf("\n");
}
