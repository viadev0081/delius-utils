#!/usr/bin/bash

mkdir -p bin/

function build {
    clang src/main.c -o bin/arglog
}

build 
