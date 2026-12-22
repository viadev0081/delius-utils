#!/usr/bin/bash

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
)

function build {
    local root
    root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    cd "$root" || exit 1

    mkdir -p bin/

    clang++ "${CXX_FLAGS[@]}" src/main.cpp -o bin/ffl -lncursesw || exit 1
    bin/ff-logos
}

build
