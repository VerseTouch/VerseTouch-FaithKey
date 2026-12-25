#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
bin="$(mktemp)"
trap 'rm -f "$bin"' EXIT
c++ -std=c++11 -Wall -Wextra -Werror -pedantic core_test.cpp -o "$bin"
"$bin"
