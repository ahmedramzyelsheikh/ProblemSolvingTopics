#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root/java"

mvn -B -q verify

actual="$(printf '3\n1 2 3\n' | java -cp target/classes Main | tr -d '\r')"
[ "$actual" = "6" ] || { echo "contest template printed '$actual'" >&2; exit 1; }
echo "contest template OK"
