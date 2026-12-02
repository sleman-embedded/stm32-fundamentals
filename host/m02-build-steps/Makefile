hello: main.o
	gcc main.o -o hello

main.o: main.s
	gcc -c main.s -o main.o

main.s: main.i
	gcc -S main.i -o main.s

main.i: main.c
	gcc -E main.c -o main.i

clean:
	rm -f main.i main.s main.o hello hello.exe