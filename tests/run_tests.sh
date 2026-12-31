#!/usr/bin/env bash
# Golden-output and error-handling tests for all programs.
# Usage: BIN_DIR=/path/to/binaries ./tests/run_tests.sh
set -u

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BIN_DIR="${BIN_DIR:-$ROOT/build}"
PROGRAMS=(number_triangle inverse_number_triangle alphabet_triangle star_x
          basic_2d snake_print spiral_print wave_print)

passed=0
failed=0

pass() { echo "PASS  $1"; passed=$((passed + 1)); }
fail() { echo "FAIL  $1"; failed=$((failed + 1)); }

for prog in "${PROGRAMS[@]}"; do
    if [ ! -x "$BIN_DIR/$prog" ]; then
        fail "$prog (binary missing in $BIN_DIR)"
        continue
    fi

    for input in "$ROOT"/tests/input/"$prog"*.in; do
        [ -e "$input" ] || continue
        name="$(basename "$input" .in)"
        expected="$ROOT/tests/expected/$name.out"
        actual="$(mktemp)"

        if "$BIN_DIR/$prog" < "$input" > "$actual" 2>/dev/null && diff -u "$expected" "$actual"; then
            pass "$name"
        else
            fail "$name"
        fi
        rm -f "$actual"
    done
done

# Invalid inputs must be rejected cleanly (non-zero exit, no crash/hang).
expect_failure() {
    local label="$1" prog="$2" input="$3"
    if printf '%s\n' "$input" | "$BIN_DIR/$prog" >/dev/null 2>&1; then
        fail "$label (expected non-zero exit)"
    else
        pass "$label"
    fi
}

expect_failure "number_triangle: zero rows"      number_triangle          "0"
expect_failure "number_triangle: non-numeric"    number_triangle          "abc"
expect_failure "number_triangle: empty input"    number_triangle          ""
expect_failure "alphabet_triangle: 27 rows"      alphabet_triangle        "27"
expect_failure "star_x: negative rows"           star_x                   "-3"
expect_failure "basic_2d: dimension too large"   basic_2d                 "101"
expect_failure "spiral_print: short element list" spiral_print            "2 2 1 2 3"

echo "----------------------------------------"
echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
