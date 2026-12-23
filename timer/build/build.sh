#!/usr/bin/bash

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -I~/dev/timer/lib
)

SOURCES=(
    src/main.cpp
    src/lib/lib.cpp
)

function build {
    local root
    root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    cd "$root" || exit 1

    mkdir -p bin/

    clang++ "${CXX_FLAGS[@]}" "${SOURCES[@]}" -o bin/timer -lncursesw || exit 1
    bin/timer
}

build
