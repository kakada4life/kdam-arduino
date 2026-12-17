#!/usr/bin/env bash
# Compile every Kdam library example for one or more KDAM boards.
#
#   tools/compile_examples.sh [FQBN ...]
#
# Default FQBN: kdam:esp32:kdam_esp32s3
# Set ARDUINO_CLI to use a specific arduino-cli binary (default: arduino-cli).
# The KDAM platform and the Kdam library must already be installed / linked.
set -u

CLI="${ARDUINO_CLI:-arduino-cli}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
FQBNS=("$@")
[ ${#FQBNS[@]} -eq 0 ] && FQBNS=("kdam:esp32:kdam_esp32s3")

fail=0
for fqbn in "${FQBNS[@]}"; do
  echo "### $fqbn"
  printf '%-14s %-6s %s\n' "EXAMPLE" "RESULT" "SIZE"
  for dir in "$ROOT"/library/examples/*/; do
    name="$(basename "$dir")"
    log="$(mktemp)"
    if $CLI compile --fqbn "$fqbn" --warnings default "$dir" >"$log" 2>&1; then
      size="$(grep -o 'Sketch uses [0-9]* bytes ([0-9]*%)' "$log" | sed 's/Sketch uses //')"
      printf '%-14s %-6s %s\n' "$name" "OK" "$size"
    else
      printf '%-14s %-6s\n' "$name" "FAIL"
      sed 's/^/    /' "$log"
      fail=1
    fi
    rm -f "$log"
  done
done
exit $fail
