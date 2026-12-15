#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -Itests/stubs -Isrc tests/test_copy.cpp src/ecmcDAQDataChannel.cpp -o "$tmp/test_copy"
"$tmp/test_copy" > "$tmp/output" || { tail -40 "$tmp/output"; exit 1; }
tail -1 "$tmp/output"
