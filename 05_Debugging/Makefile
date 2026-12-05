CC = gcc
CFLAGS = -O0 -g -Wall -Wextra
GDB = gdb
GDBFLAGS = --batch --quiet

.PHONY: all test clean

all: range

range: range.c
	$(CC) $(CFLAGS) $< -o $@

test: range
	$(GDB) $(GDBFLAGS) -x test1.gdb ./range > test1.log
	grep '^@@@' test1.log > test1.out
	diff -u test1.expected test1.out

	$(GDB) $(GDBFLAGS) -x test2.gdb ./range > test2.log
	grep '^@@@' test2.log > test2.out
	diff -u test2.expected test2.out

	@echo "All tests passed"

clean:
	rm -f range test1.log test2.log test1.out test2.out
