#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
build="$root/cpp/build"

cmake -S "$root/cpp" -B "$build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$build" -j "$(nproc)"
ctest --test-dir "$build" --output-on-failure

for suite_dir in "$build"/stress/*/; do
  suite="$(basename "$suite_dir")"
  echo "stress suite: $suite"
  bash "$root/scripts/stress.sh" "$suite_dir/gen" "$suite_dir/brute" "$suite_dir/fast" 300
  if [ -x "$suite_dir/wrong" ]; then
    if bash "$root/scripts/stress.sh" "$suite_dir/gen" "$suite_dir/brute" "$suite_dir/wrong" 300; then
      echo "the stress test did not catch the wrong solution of $suite" >&2
      exit 1
    fi
    echo "wrong solution of $suite was caught as expected"
  fi
done

actual="$(printf '3\n1 2 3\n' | "$build/contest_main")"
[ "$actual" = "6" ] || { echo "contest template printed '$actual'" >&2; exit 1; }
echo "contest template OK"
