#!/usr/bin/bash

# EXCLUSIVELY FOR FCMD !!!

function install-binaries {
    echo "Installing cash-terminal binary"
    if sudo cp -r ../build/cash-terminal/bin/ct /usr/bin/; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi

    echo "Installing change-script binary"
    if sudo cp -r ../build/change-script/bin/cs /usr/bin/; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi 

    echo "Installing fastfetch-logos binary"
    if sudo cp -r ../build/fastfetch-logos/bin/ffl /usr/bin/; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi 

    echo "Installing timer binary"
    if sudo cp -r ../build/timer/bin/timer /usr/bin/; then 
        echo "DONE"
    else
        echo "ERROR" >&2
    fi
}

install-binaries
