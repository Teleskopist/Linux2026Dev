lib_LTLIBRARIES = libbuf.la

libbuf_la_SOURCES = buf.c
libbuf_la_LDFLAGS = -version-info 0:0:0

include_HEADERS = buf.h

AM_CFLAGS = -Wall -Wextra

check_PROGRAMS = tests

tests_SOURCES = tests.c
tests_CFLAGS = $(AM_CFLAGS) $(CHECK_CFLAGS)
tests_LDADD = libbuf.la $(CHECK_LIBS)

TESTS = tests

EXTRA_DIST = UNLICENSE README.md

.PHONY: coverage

coverage:
	@test -f .libs/buf.gcno || { echo "Rebuild with --coverage first"; exit 1; }
	CK_FORK=no $(MAKE) check
	gcov -b -o .libs/buf.o buf.c

CLEANFILES = *.gcov *.gcda *.gcno
