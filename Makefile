LIB = lib
SRC = src
INCLUDE = include
BUILD = build

vpath %.c ./src
vpath %.h ./include
vpath %.o ./lib

CC = gcc
CFLAGS = -Wall -Wextra
INCLUDES = -I$(INCLUDE)

objects = main.o graphml.o  hashmap.o xml.o yxml.o vector.o matrix.o algo.o verbose.o
SUBDIR_OBJS := $(objects:%=lib/%)


k_core: $(objects)
	$(CC) $(CFLAGS) $(SUBDIR_OBJS) -o $(BUILD)/$@


test_matrix: vector.o matrix.o test/test_css_matrix.c
	mkdir -p build/tests/
	$(CC) $(CFLAGS) -I$(INCLUDE) lib/vector.o lib/matrix.o test/test_css_matrix.c -o build/tests/test_matrix
	./build/tests/test_matrix

test_vector: vector.o test/test_vector.c
	mkdir -p build/tests/
	$(CC) $(CFLAGS) -I$(INCLUDE) lib/vector.o test/test_vector.c -o build/tests/test_vector
	./build/tests/test_vector

test_core: graphml.o  hashmap.o xml.o yxml.o vector.o matrix.o algo.o verbose.o test/test_core.c
	mkdir -p build/tests/
	$(CC) $(CFLAGS) -I$(INCLUDE) lib/graphml.o  lib/hashmap.o lib/xml.o lib/yxml.o lib/vector.o lib/matrix.o lib/algo.o lib/verbose.o test/test_core.c -o build/tests/test_core
	./build/tests/test_core

$(objects): %.o: %.c
	$(CC) -c $(CFLAGS) $< -o $(LIB)/$@ $(INCLUDES)

doc:
	doxygen Doxyfile

clean:
	rm -rf lib/*
	rm -rf build/*
