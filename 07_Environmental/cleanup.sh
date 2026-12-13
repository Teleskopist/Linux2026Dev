#!/bin/sh

set -eu

cd "$(dirname "$0")"

if [ -f Makefile ]; then
    make distclean
fi

rm -rf autom4te.cache .deps

rm -f configure configure~ \
    aclocal.m4 \
    config.h.in config.h.in~ \
    Makefile.in \
    compile \
    depcomp \
    install-sh \
    missing \
    test-driver
