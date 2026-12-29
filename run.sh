#!/bin/sh
set -eu
cd "$(dirname "$0")"
time cc -O2 -std=c11 -Wall -Wextra -o framework framework.c -lm
time ./framework
