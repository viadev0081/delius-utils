#!/usr/bin/bash

function build_programs {
    local root
    root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
    cd "$root" || exit 1

    mkdir -p bin/

    gfortran -J ./bin cmd.f95 -o bin/fcmd
}

build_programs
