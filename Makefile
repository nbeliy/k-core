LIB = lib
SRC = src
INCLUDE = include
BUILD = build
TESTS = $(BUILD)/tests
BENCH = $(BUILD)/benchmarks

vpath %.c ./src
vpath %.h ./include
vpath %.o ./lib

CC = gcc
CFLAGS = -Wall -Wextra
INCLUDES = -I$(INCLUDE)

objects = graphml.o  hashmap.o xml.o yxml.o vector.o matrix.o algo.o verbose.o
SUBDIR_OBJS := $(objects:%=lib/%)


k_core: src/main.c $(objects)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(BUILD)/$@

test_all: test_matrix test_vector test_core

test_matrix: test/test_css_matrix.c $(objects)
	mkdir -p $(TESTS)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(TESTS)/$@
	./$(TESTS)/$@

test_vector: test/test_vector.c $(objects)
	mkdir -p $(TESTS)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(TESTS)/$@
	./$(TESTS)/$@

test_core: test/test_core.c $(objects)
	mkdir -p $(TESTS)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(TESTS)/$@
	./$(TESTS)/$@

bench_graphml: test/benchmark_graphml.c $(objects)
	mkdir -p $(BENCH)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(BENCH)/$@ -lm

bench_core: test/benchmark_core.c $(objects)
	mkdir -p $(BENCH)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(SUBDIR_OBJS) -o $(BENCH)/$@ -lm

$(objects): %.o: %.c
	$(CC) -c $(CFLAGS) $< -o $(LIB)/$@ $(INCLUDES)

doc:
	doxygen Doxyfile

clean:
	rm -rf lib/*
	rm -rf build/*
