all: slow fast

slow: main.c
	gcc -Wall -Wextra -O0 main.c -o slow

fast: main.c
	gcc -Wall -Wextra -O2 main.c -o fast

clean:
	rm -f slow fast slow.exe fast.exe