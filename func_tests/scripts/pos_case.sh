#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")" || exit
if ! ../../app.exe < "$1" > file_result.txt ; then
    exit 1
fi
if ./comparator.sh "file_result.txt" "$2" ; then
    exit 0
else
    exit 1
fi
