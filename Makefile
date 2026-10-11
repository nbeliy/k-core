# gcc -Wall main.c -l:libmxml4.a -I/opt/local/include/libmxml4 -L/opt/local/lib
LIB = lib
SRC = src
INCLUDE = include
BUILD = build

vpath %.c ./src
vpath %.h ./include
vpath %.o ./lib

I_LIBXML4 = -I/opt/local/include/libmxml4
L_LIBXML4 = -L/opt/local/lib -l:libmxml4.a

GCC_COMMAND = gcc -Wall -I$(INCLUDE) -L$(LIB)
CC = gcc
CFLAGS = -Wall -I$(INCLUDE) -L$(LIB)

objects = $(notdir $(patsubst %.c,%.o,$(wildcard $(SRC)/*.c)))

k_core: $(objects)
	$(CC) $(CFLAGS) $(I_LIBXML4) $^ $(L_LIBXML4) -o $(BUILD)/$@

#test_matrix: $(LIB)/css_matrix.o test/test_css_matrix.c
#	@$(GCC_COMMAND) test/test_css_matrix.c  $(LIB)/css_matrix.o -o build/tests/test_matrix
#	./build/tests/test_matrix

$(objects): %.o: %.c
	$(CC) -c $(CFLAGS) $< -o $(LIB)/$@

clean:
	rm -rf lib/*
	rm -rf build/*
