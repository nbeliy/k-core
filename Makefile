# gcc -Wall main.c -l:libmxml4.a -I/opt/local/include/libmxml4 -L/opt/local/lib

main: main.c hashmap.o
	gcc -Wall main.c lib/hashmap.o -l:libmxml4.a -I/opt/local/include/libmxml4 -Iinclude -L/opt/local/lib -o main

hashmap.o: src/hashmap.c include/hashmap.h
	gcc -Wall -c src/hashmap.c -Iinclude -o lib/hashmap.o

clean:
	rm main | true
	rm lib/* | true
