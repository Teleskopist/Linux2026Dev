#!/bin/bash

set -eu

MOVE="$PWD/move"
LIB="$PWD/libprotect.so"

DIR=$(mktemp -d)
trap 'rm -rf "$DIR"' EXIT

SRC="$DIR/PROTECT.txt"
DST="$DIR/output.txt"
REF="$DIR/reference.txt"

echo "Important data" > "$SRC"
cp "$SRC" "$REF"

result=0

LD_PRELOAD="$LIB" "$MOVE" "$SRC" "$DST" || result=$?

if [ "$result" -ne 10 ] ||
   ! cmp -s "$SRC" "$REF" ||
   [ -e "$DST" ]; then
    echo "FAIL: Protected file"
    exit 1
fi

echo "PASS: Protected file"

SRC="$DIR/input.txt"
cp "$REF" "$SRC"

LD_PRELOAD="$LIB" "$MOVE" "$SRC" "$DST"

if [ -e "$SRC" ] || ! cmp -s "$DST" "$REF"; then
    echo "FAIL: Unprotected file"
    exit 1
fi

echo "PASS: Unprotected file"

echo "All LD_PRELOAD tests passed"
