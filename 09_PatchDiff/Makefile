CC = gcc
CFLAGS = -std=c11 -O0 -g -Wall -Wextra

PROGRAMS = maze maze1 maze2 maze3
GENERATED = maze1.c maze2.c maze3.c

.PHONY: all run clean
.DELETE_ON_ERROR:

all: $(PROGRAMS)

maze: maze.c
	$(CC) $(CFLAGS) $< -o $@

maze1.c: maze.c 01-size.patch
	patch -o $@ $< < 01-size.patch

maze2.c: maze1.c 02-symbol.patch
	patch -o $@ $< < 02-symbol.patch

maze3.c: maze2.c 03-seed.patch
	patch -o $@ $< < 03-seed.patch

maze1: maze1.c
	$(CC) $(CFLAGS) $< -o $@

maze2: maze2.c
	$(CC) $(CFLAGS) $< -o $@

maze3: maze3.c
	$(CC) $(CFLAGS) $< -o $@

run: all
	./maze
	./maze1 4
	./maze2 ' X' 6
	./maze3 42 '.#' 8

clean:
	rm -f $(PROGRAMS) $(GENERATED) *.orig *.rej
