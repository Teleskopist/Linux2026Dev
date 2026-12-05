#!/bin/bash

set -eu

MOVE="$(pwd)/move"
WORKDIR=$(mktemp -d)

trap 'rm -rf "$WORKDIR"' EXIT

SRC="$WORKDIR/input.txt"
DST="$WORKDIR/output.txt"
REF="$WORKDIR/reference.txt"
LOG="$WORKDIR/trace.log"

prepare_files() {
    rm -f "$SRC" "$DST" "$REF" "$LOG"

    case "$1" in
        small)
            echo "Hello, world!" > "$SRC"
            ;;
        large)
            dd if=/dev/zero of="$SRC" bs=4096 count=4 status=none
            ;;
        empty)
            touch "$SRC"
            ;;
        overwrite)
            echo "Hello, world!" > "$SRC"
            echo "Old data" > "$DST"
            ;;
    esac

    cp "$SRC" "$REF"
}

fail() {
    echo "FAIL: $1" >&2

    if [ -f "$LOG" ]; then
        cat "$LOG" >&2
    fi

    exit 1
}

check_file() {
    local file="$1"
    local expected="$2"

    case "$expected" in
        missing)
            [ ! -e "$file" ]
            ;;
        exists)
            [ -f "$file" ]
            ;;
        unchanged)
            [ -f "$file" ] && cmp -s "$file" "$REF"
            ;;
    esac
}

trace() {
    local result=0

    strace -y -o "$LOG" "$@" || result=$?

    if ! grep -q INJECTED "$LOG"; then
        return 125
    fi

    return "$result"
}

run_test() {
    local name="$1"
    local expected_code="$2"
    local size="$3"
    local expected_src="$4"
    local expected_dst="$5"

    shift 5

    prepare_files "$size"

    local result=0
    "$@" || result=$?

    if [ "$result" -ne "$expected_code" ]; then
        fail "$name: expected code $expected_code, got $result"
    fi

    if ! check_file "$SRC" "$expected_src"; then
        fail "$name: incorrect source file state"
    fi

    if ! check_file "$DST" "$expected_dst"; then
        fail "$name: incorrect destination file state"
    fi

    echo "PASS: $name"
}

# Normal execution

run_test "Normal move" 0 small missing unchanged \
    "$MOVE" "$SRC" "$DST"

run_test "Empty file" 0 empty missing unchanged \
    "$MOVE" "$SRC" "$DST"

run_test "Overwrite destination" 0 overwrite missing unchanged \
    "$MOVE" "$SRC" "$DST"

# Argument errors

run_test "Invalid arguments" 1 small unchanged missing \
    "$MOVE"

run_test "Identical filenames" 2 small unchanged missing \
    "$MOVE" "$SRC" "$SRC"

# Opening errors

run_test "Open source error" 3 small unchanged missing \
    trace -P "$SRC" \
    -e inject=openat:error=EACCES:when=1 \
    "$MOVE" "$SRC" "$DST"

run_test "Open destination error" 4 small unchanged missing \
    trace -P "$DST" \
    -e inject=openat:error=EACCES:when=1 \
    "$MOVE" "$SRC" "$DST"

# Reading and writing errors

run_test "Write error" 5 large unchanged missing \
    trace -P "$DST" \
    -e inject=write:error=EIO:when=1 \
    "$MOVE" "$SRC" "$DST"

run_test "Read error" 6 small unchanged missing \
    trace -P "$SRC" \
    -e inject=read:error=EIO:when=1 \
    "$MOVE" "$SRC" "$DST"

run_test "Flush error" 7 small unchanged missing \
    trace -P "$DST" \
    -e inject=write:error=EIO:when=1 \
    "$MOVE" "$SRC" "$DST"

# Closing errors

run_test "Close destination error" 8 small unchanged missing \
    trace -P "$DST" \
    -e inject=close:error=EIO:when=1 \
    "$MOVE" "$SRC" "$DST"

run_test "Close source error" 9 small unchanged missing \
    trace -P "$SRC" \
    -e inject=close:error=EIO:when=1 \
    "$MOVE" "$SRC" "$DST"

# Removal errors

run_test "Remove source error" 10 small unchanged missing \
    trace -P "$SRC" \
    -e inject=unlink:error=EACCES:when=1 \
    "$MOVE" "$SRC" "$DST"

run_test "Remove destination error" 11 small unchanged exists \
    trace -P "$SRC" -P "$DST" \
    -e inject=read:error=EIO:when=1 \
    -e inject=unlink:error=EACCES:when=1 \
    "$MOVE" "$SRC" "$DST"

echo "All move tests passed"
