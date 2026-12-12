#!/usr/bin/bash

SOURCES=(
    src/main.cpp
    src/lib/lib.cpp
    src/lib/utf8-helpers.cpp
)

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -Isrc/lib/lib.hpp
)

function build {
    cd ~/delius-utils/change-script || exit 1
    mkdir -p bin/
    clang++ "${CXX_FLAGS[@]}" "${SOURCES[@]}" -o bin/cs -lncursesw || exit 1
    bin/cs
}

build
