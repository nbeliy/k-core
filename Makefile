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

objects = main.o graphml.o  hashmap.o xml.o yxml.o vector.o matrix.o algo.o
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

$(objects): %.o: %.c
	$(CC) -c $(CFLAGS) $< -o $(LIB)/$@ $(INCLUDES)

clean:
	rm -rf lib/*
	rm -rf build/*

show:
	@echo OBJS $(OBJS)
	@echo SUBDIR_OBJS $(SUBDIR_OBJS)
	@echo SUBDIR_SRC $(SUBDIR_SRC)
