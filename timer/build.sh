#!/usr/bin/bash

CXX_FLAGS=(
    -std=c++17
    -O2
    -Wall
    -Wextra
    -I~/dev/timer/lib
)

function build {
    cd ~/dev/timer || exit 1
    mkdir -p bin/
    clang++ "${CXX_FLAGS[@]}" src/main.cpp src/lib/lib.cpp -o bin/timer -lncursesw || exit 1
    bin/timer
}

build
