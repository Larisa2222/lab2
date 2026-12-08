CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic

.PHONY: all clean

all: avlset

avlset: avlset.c
	$(CC) $(CFLAGS) avlset.c -o avlset

clean:
	rm -f avlset
