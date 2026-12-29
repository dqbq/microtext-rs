#!/bin/sh
set -eu
cd "$(dirname "$0")"
CC="${CC:-cc}"
"$CC" -O2 -std=c11 -Wall -Wextra -o optimizer optimizer.c -lm
out="$(./optimizer)" || { echo "FAIL: DAM divergence or crash" >&2; exit 1; }
printf '%s\n' "$out"
rows="$(printf '%s\n' "$out" | wc -l)"
[ "$rows" -eq 10 ] || { echo "FAIL: expected 10 lines, got $rows" >&2; exit 1; }
if printf '%s\n' "$out" | grep -E ',dam,.*,1$' >/dev/null; then
  echo "FAIL: DAM diverged" >&2; exit 1; fi
echo "OK: all runs complete, DAM did not diverge"
