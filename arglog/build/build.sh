#!/usr/bin/bash

function build {
    local root
    root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    cd "$root" || exit 1

    mkdir -p bin/

    clang src/main.c -o bin/arglog
}

build
