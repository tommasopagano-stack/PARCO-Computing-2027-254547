build-all: build-main build-input

build-main:
	gcc hh.c vector.c -o hh

build-input:
	gcc input_range.c -o range

run: build-main
	./hh

run-all: build-all
	./range 50
	./hh
