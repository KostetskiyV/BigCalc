#!/bin/bash
clang -std=c99 -g -Wall -Werror -Wpedantic -Wextra -Wvla -Wfloat-equal -Wfloat-conversion -fsanitize=memory -fPIE -pie -fno-omit-frame-pointer -o app.exe ./*.c -lm