#include <stdio.h>
#include "vector.h"

int main (int argc, char **argv) {

	if (argc != 2) {
		printf("usage %s <range_size>\n", argv[0]);
		return 1;
	}

	int N = atoi(argv[1]);

	FILE* f = fopen("input.txt", "w");
	char *buff = (char*)malloc(sizeof(char) * 64);

	fprintf(f, "%d\n", N);

	for (int i = 0; i < N; ++i) {
		fprintf(f, "%d\n", i +1);
	}
}
