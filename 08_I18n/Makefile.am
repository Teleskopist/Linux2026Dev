SUBDIRS = po

bin_PROGRAMS = guess

guess_SOURCES = guess.c
guess_LDADD = $(LIBINTL)

AM_CFLAGS = -Wall -Wextra
AM_CPPFLAGS = -DLOCALEDIR='"$(localedir)"'
