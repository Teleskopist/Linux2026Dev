CC = gcc
CFLAGS = -O0 -g -Wall -Wextra

prefix = /usr/local
bindir = $(prefix)/bin
libdir = $(prefix)/lib

.PHONY: all test install clean

all: move libprotect.so

move: move.c
	$(CC) $(CFLAGS) $< -o $@

libprotect.so: protect.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ -ldl

test: all
	bash test.sh
	bash test_protect.sh

install: all
	install -D -m 755 move $(DESTDIR)$(bindir)/move
	install -D -m 755 libprotect.so $(DESTDIR)$(libdir)/move/libprotect.so
	install -D -m 755 safemove $(DESTDIR)$(bindir)/safemove
	sed -i 's|^LIB=.*|LIB="$(libdir)/move/libprotect.so"|' $(DESTDIR)$(bindir)/safemove

clean:
	rm -f move libprotect.so trace.log trace_error.log
