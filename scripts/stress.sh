#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -lt 3 ]; then
  echo "usage: stress.sh <generator> <brute> <candidate> [iterations]" >&2
  exit 2
fi

generator="$1"
brute="$2"
candidate="$3"
iterations="${4:-500}"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

for ((seed = 1; seed <= iterations; seed++)); do
  "$generator" "$seed" > "$work/input.txt"
  "$brute" < "$work/input.txt" > "$work/expected.txt"
  "$candidate" < "$work/input.txt" > "$work/actual.txt"
  if ! cmp -s "$work/expected.txt" "$work/actual.txt"; then
    echo "MISMATCH on seed $seed"
    echo "--- input ---"
    cat "$work/input.txt"
    echo "--- expected ---"
    cat "$work/expected.txt"
    echo "--- actual ---"
    cat "$work/actual.txt"
    exit 1
  fi
done

echo "OK: $iterations random tests passed"
