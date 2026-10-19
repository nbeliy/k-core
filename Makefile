LIB = lib
SRC = src
INCLUDE = include
BUILD = build

vpath %.c ./src
vpath %.h ./include
vpath %.o ./lib

GCC_COMMAND = gcc -Wall -I$(INCLUDE) -L$(LIB)
CC = gcc
CFLAGS = -Wall -Wextra -I$(INCLUDE) -L$(LIB)

objects = main.o graphml.o  hashmap.o xml.o yxml.o css_matrix.o

k_core: $(objects)
	$(CC) $(CFLAGS) $(I_LIBXML4) $^ $(L_LIBXML4) -o $(BUILD)/$@

test_matrix: css_matrix.o test/test_css_matrix.c
	mkdir -p build/tests/
	$(GCC_COMMAND) $^ -o build/tests/test_matrix
	./build/tests/test_matrix

$(objects): %.o: %.c
	$(CC) -c $(CFLAGS) $< -o $(LIB)/$@

clean:
	rm -rf lib/*
	rm -rf build/*
