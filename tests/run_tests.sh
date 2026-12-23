#!/usr/bin/env bash
# Compiles SolarTracker.ino against minimal Arduino stubs and runs the
# host-side simulation tests. Requires a C++ compiler (g++ or clang++).
set -euo pipefail

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$DIR/.." && pwd)"

if ! command -v g++ >/dev/null 2>&1 && ! command -v clang++ >/dev/null 2>&1; then
    echo "error: no C++ compiler (g++ or clang++) found" >&2
    exit 1
fi
if ! command -v g++ >/dev/null 2>&1; then
    CXX=clang++
else
    CXX=g++
fi

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

"$CXX" -std=c++11 -Wall -Wextra -Werror -I "$DIR/arduino_stubs" \
    -include Arduino.h \
    -x c++ "$ROOT/SolarTracker.ino" \
    -x c++ "$DIR/simulate.cpp" \
    -o "$TMP/solar_tracker_test"

"$TMP/solar_tracker_test"
