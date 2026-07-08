#!/usr/bin/env bash
# EdgeAgent smoke test (macOS / Linux)
# Usage: ./scripts/smoke_test.sh
# Exits with code 0 when all cases pass, 1 otherwise.

set -u

repo_root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$repo_root/build"

# Locate edgeagent_cli (path differs between single- and multi-config generators).
exe="$(find "$build_dir" -type f -name edgeagent_cli 2>/dev/null | head -n 1)"

if [ -z "$exe" ]; then
    echo "FAIL: edgeagent_cli not found under '$build_dir'. Build the project first:"
    echo "  cmake -S . -B build"
    echo "  cmake --build build"
    exit 1
fi

inputs=(
    "hello"
    "echo hi"
    "calc 1+2"
    "calc 8/2"
    "calc 1/0"
    "calc abc"
)
expected=(
    "Hello, I am EdgeAgent."
    "hi"
    "3"
    "4"
    "Division by zero"
    "Invalid expression"
)

stdin_data="$(printf '%s\n' "${inputs[@]}"; echo exit)"
output="$(printf '%s\n' "$stdin_data" | "$exe")"

# Extract the text after each "Assistant:" marker.
replies=()
while IFS= read -r line; do
    case "$line" in
        *Assistant:*)
            replies+=("$(printf '%s' "$line" | sed 's/.*Assistant:[[:space:]]*//')")
            ;;
    esac
done <<EOF
$output
EOF

if [ "${#replies[@]}" -ne "${#inputs[@]}" ]; then
    echo "FAIL: expected ${#inputs[@]} replies, got ${#replies[@]}."
    echo "--- raw output ---"
    printf '%s\n' "$output"
    exit 1
fi

failed=0
i=0
while [ "$i" -lt "${#inputs[@]}" ]; do
    reply="${replies[$i]}"
    want="${expected[$i]}"
    if printf '%s' "$reply" | grep -qF "$want"; then
        printf 'PASS  %-12s -> %s\n' "${inputs[$i]}" "$reply"
    else
        printf 'FAIL  %-12s -> got "%s", expected to contain "%s"\n' "${inputs[$i]}" "$reply" "$want"
        failed=$((failed + 1))
    fi
    i=$((i + 1))
done

if [ "$failed" -gt 0 ]; then
    echo
    echo "Smoke test FAILED: $failed/${#inputs[@]} case(s)."
    exit 1
fi

echo
echo "Smoke test PASSED: ${#inputs[@]}/${#inputs[@]} cases."
exit 0
