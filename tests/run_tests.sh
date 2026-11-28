#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

TEST_BIN="tests/test_addressbook"
trap 'rm -f "$TEST_BIN" tests/test_contacts.csv' EXIT

gcc -std=c11 -Wall -Wextra -Wpedantic -O2 \
    tests/test_addressbook.c addressbook.c -o "$TEST_BIN"

"./$TEST_BIN"
