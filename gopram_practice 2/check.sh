#!/usr/bin/env bash
# Usage: ./check.sh NN [sol] [args...]
#   ./check.sh 04          -> compile+run exercises/04
#   ./check.sh 04 sol      -> compile+run solutions/04
#   ./check.sh 13 sol 9 3  -> pass extra args to the program
set -e
num="$1"; shift || true
dir="exercises"
if [ "$1" = "sol" ]; then dir="solutions"; shift; fi
src=$(ls "$dir/${num}_"*.c 2>/dev/null | head -1)
if [ -z "$src" ]; then echo "No exercise $num in $dir/"; exit 1; fi
out="/tmp/gopram_${num}"
echo ">> gcc -Wall -Wextra -std=c11 $src"
gcc -Wall -Wextra -std=c11 "$src" -o "$out"
echo ">> running:"
"$out" "$@"
