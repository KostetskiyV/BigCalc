#!/bin/bash
clang -std=c99 -g -Wall -Werror -Wpedantic -Wextra -Wvla -fsanitize=undefined -fno-omit-frame-pointer -Wfloat-equal -Wfloat-conversion -o app.exe ./*.c -lm