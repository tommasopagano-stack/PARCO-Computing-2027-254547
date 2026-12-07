def_input: def_input.c ./lib/graph.c ./lib/graph.h
	gcc def_input.c ./lib/graph.c -o def_input -g -Wall

test: test_spmv.c ./lib/graph.c ./lib/graph.h
	gcc test_spmv.c ./lib/graph.c -o test -g -Wall

