#!/bin/bash

set -eu

RHASHER="$PWD/rhasher"
DIR=$(mktemp -d)

trap 'rm -rf "$DIR"' EXIT

FILE="$DIR/input.txt"
printf 'hello' > "$FILE"

check_hash() {
    local command="$1"
    local expected="$2"

    local result
    result=$(printf '%s\n' "$command" | "$RHASHER")

    if [ "$result" != "$expected" ]; then
        echo "FAIL: $command"
        echo "Expected: $expected"
        echo "Received: $result"
        exit 1
    fi

    echo "PASS: $command"
}

MD5=$(md5sum "$FILE" | cut -d ' ' -f 1)
SHA1=$(sha1sum "$FILE" | cut -d ' ' -f 1)

# Hexadecimal hashes of files
check_hash "MD5 $FILE" "$MD5"
check_hash "SHA1 $FILE" "$SHA1"

# Hexadecimal hashes of strings
check_hash 'MD5 "hello"' "$MD5"
check_hash 'SHA1 "hello"' "$SHA1"

# Base64 hashes
check_hash 'md5 "hello"' "XUFAKrxLKna5cZ2REBfFkg=="
check_hash 'sha1 "hello"' "qvTGHdzF6KLavt4PO0gs2a6pQ00="

# Tiger Tree Hash of an empty string
check_hash 'TTH ""' \
    "5d9ed00a030e638bdb753a6a24fb900e5a63b8e73e6c25b6"

echo "All tests passed"
