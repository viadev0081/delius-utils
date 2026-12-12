#!/usr/bin/bash

SOURCES=(
    src/main.cpp
    src/lib/lib.cpp
)

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -I~/dev/timer/lib
)

function build {
    cd ~/delius-utils/timer || exit 1
    mkdir -p bin/
    clang++ "${CXX_FLAGS[@]}" "${SOURCES[@]}" -o bin/timer -lncursesw || exit 1
    bin/timer
}

build
