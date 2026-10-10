# gcc -Wall main.c -l:libmxml4.a -I/opt/local/include/libmxml4 -L/opt/local/lib
LIB = lib
SRC = src
INCLUDE = include
BUILD = build

I_LIBXML4 = -I/opt/local/include/libmxml4
L_LIBXML4 = -L/opt/local/lib -l:libmxml4.a

GCC_COMMAND = gcc -Wall -I$(INCLUDE) -L$(LIB)



objects = $(LIB)/main.o $(LIB)/hashmap.o $(LIB)/css_matrix.o $(LIB)/graphml.o

k_core: $(objects)
	@$(GCC_COMMAND) -o $(BUILD)/k_core $(I_LIBXML4) $(objects) $(L_LIBXML4)

$(LIB)/main.o: src/main.c
	@$(GCC_COMMAND) -c -o $(LIB)/main.o $(SRC)/main.c

$(LIB)/hashmap.o: $(SRC)/hashmap.c $(INCLUDE)/hashmap.h
	@$(GCC_COMMAND) -c $(SRC)/hashmap.c -o $(LIB)/hashmap.o

$(LIB)/graphml.o: $(SRC)/graphml.c $(INCLUDE)/graphml.h
	@$(GCC_COMMAND) -c $(SRC)/graphml.c -o $(LIB)/graphml.o

$(LIB)/css_matrix.o: $(SRC)/css_matrix.c $(INCLUDE)/css_matrix.h
	@$(GCC_COMMAND) -c $(SRC)/css_matrix.c -o $(LIB)/css_matrix.o

test_matrix: $(LIB)/css_matrix.o test/test_css_matrix.c
	@$(GCC_COMMAND) test/test_css_matrix.c  $(LIB)/css_matrix.o -o build/tests/test_matrix
	./build/tests/test_matrix

clean:
	rm -rf lib/*
	rm -rf build/*
