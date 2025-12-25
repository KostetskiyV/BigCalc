#!/bin/bash
text1=""
text2=()
while IFS= read -r line; do
    if [ -n "$line" ]; then
        text1=("$line")
    fi
done < "$1"

while IFS= read -r line; do
    if [ -n "$line" ]; then
        text2+=("$line")
    fi
done < "$2"

for index in "${!text1[@]}"; do
    if [ "${text1[$index]}" = "${text2[$index]}" ]; then
        continue
    else
        exit 1
    fi
done
exit 0
