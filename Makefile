CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g -fsanitize=address,undefined

all: arena test_arena

arena: main.c arena.c arena.h
		$(CC) $(CFLAGS) main.c arena.c -o arena

test_arena: tests/test_arena.c arena.c arena.h
		$(CC) $(CFLAGS) -I. tests/test_arena.c arena.c -o test_arena

test: test_arena
		./test_arena

clean:
		rm -f arena test_arena

.PHONY: all test clean
