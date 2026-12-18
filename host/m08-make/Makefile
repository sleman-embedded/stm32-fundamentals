CC 		= gcc
CFLAGS	= -Wall -Wextra

OBJS = main.o calc.o

calc: $(OBJS)
	$(CC) $(OBJS) -o calc

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f calc calc.exe $(OBJS)