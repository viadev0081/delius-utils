#!/usr/bin/bash

SOURCES=(
    src/main.cpp
    src/lib/lib.cpp
    src/lib/utf8-helpers.cpp
    src/lib/money-and-time-helpers.cpp
    src/lib/storage-and-catalog.cpp
)

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -Isrc/lib/lib.hpp
)

function build {
    local root
    root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    cd "$root" || exit 1

    mkdir -p bin/

    clang++ "${CXX_FLAGS[@]}" "${SOURCES[@]}" -o bin/ct -lncursesw || exit 1
    bin/ct
}

build
