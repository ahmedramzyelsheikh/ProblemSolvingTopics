#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root/csharp"

dotnet build ProblemSolving.slnx
dotnet test --solution ProblemSolving.slnx --no-build

actual="$(printf '3\n1 2 3\n' | dotnet run --project contest --no-build | tr -d '\r')"
[ "$actual" = "6" ] || { echo "contest template printed '$actual'" >&2; exit 1; }
echo "contest template OK"
