CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

all: laba5

laba5: main.o function.o
	$(CC) $(CFLAGS) -o laba5 main.o function.o

main.o: main.c function.h
	$(CC) $(CFLAGS) -c main.c

function.o: function.c function.h
	$(CC) $(CFLAGS) -c function.c

clean:
	rm -f *.o laba5

.PHONY: all clean
