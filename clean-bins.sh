#!/usr/bin/bash

function clean-binaries {
    echo "Removing cash-terminal binary"
    if sudo rm -f /usr/bin/ct; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi

    echo "Removing change-script binary"
    if sudo rm -f /usr/bin/cs; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi 

    echo "Removing fastfetch-logos binary"
    if sudo rm -f /usr/bin/ffl; then
        echo "DONE"
    else
        echo "ERROR" >&2
    fi 

    echo "Removing timer binary"
    if sudo rm -f /usr/bin/timer; then 
        echo "DONE"
    else
        echo "ERROR" >&2
    fi
}

clean-binaries
