# coding-in-c

A small, beginner-friendly collection of classic **C pattern-printing and matrix-traversal** programs.
Every program is self-contained, interactive, cleanly built, and covered by automated golden-output tests.

## Programs

| Program | Source | What it does |
|---|---|---|
| `number_triangle` | `src/number_triangle.c` | Prints a triangle: row `i` contains `1 2 … i`. |
| `inverse_number_triangle` | `src/inverse_number_triangle.c` | Prints an inverted triangle: row `i` contains `1 … n+1-i`. |
| `alphabet_triangle` | `src/alphabet_triangle.c` | Prints `A`, `AB`, `ABC`, … (classic alphabet & number triangle). |
| `star_x` | `src/star_x.c` | Prints an `X` pattern of `*` in an `n × n` grid. |
| `basic_2d` | `src/basic_2d.c` | Reads a 2D array of user-chosen dimensions and prints it back. |
| `snake_print` | `src/snake_print.c` | Prints a matrix in row-wise zigzag (snake) order. |
| `spiral_print` | `src/spiral_print.c` | Prints a matrix in clockwise spiral order. |
| `wave_print` | `src/wave_print.c` | Prints a matrix in column-wise wave order (restored from the old `waveprint.exe`). |

Shared, tested helpers (safe integer input, dynamic matrix allocation, aligned printing, the three traversals)
live in `src/util.h` / `src/util.c`.

## Build

Requirements: a C11 compiler (`gcc` or `clang`) and `make`.

```sh
make            # builds all programs into ./build/
make test       # builds and runs the golden-output + error-handling suite
make sanitize   # rebuilds with ASan/UBSan and runs the same suite
make clean      # removes ./build/
./build/spiral_print
```

The build uses strict flags (`-std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror`),
so the project compiles warning-free.

## Example

```text
$ ./build/spiral_print
Enter number of rows: 3
Enter number of columns: 4
Enter element [0][0]: 1
Enter element [0][1]: 2
Enter element [0][2]: 3
Enter element [0][3]: 4
Enter element [1][0]: 5
Enter element [1][1]: 6
Enter element [1][2]: 7
Enter element [1][3]: 8
Enter element [2][0]: 9
Enter element [2][1]: 10
Enter element [2][2]: 11
Enter element [2][3]: 12
Matrix:
 1  2  3  4
 5  6  7  8
 9 10 11 12
Spiral order:
1 2 3 4 8 12 11 10 9 5 6 7
```

Invalid or out-of-range input (for example `0` rows, `abc`, or a dimension over `100`) is rejected with a
clear message on `stderr` and a non-zero exit code instead of crashing or looping forever.

## What was improved

The original files were working scratch exercises with several rough edges. This version keeps every original
program and fixes the problems:

- **Build system**: added a `Makefile` with `all`, `test`, `sanitize`, and `clean` targets and strict compiler warnings.
- **Tests**: added a golden-output test runner (`tests/run_tests.sh`) covering 24 cases, plus invalid-input cases; CI runs it on every push.
- **`spiral.c` could not compile** (unbalanced braces). It mixed snake and spiral output; it is now split into
  `snake_print.c` (the snake print the file actually implemented) and `spiral_print.c` (a correct clockwise spiral
  that visits each element exactly once, unlike the old loop which double-counted inner elements and could overrun).
- **`basic2d.c` ignored the dimensions it asked for** (hard-coded `int arr[3][3]`); it now reads exactly
  `rows × cols` using a safely allocated matrix and never overflows its bounds.
- **`alphabet&numbertriangle.c`** started at `0` and printed `0` on the first row; it now prints `1..i`, and the
  intended alphabet triangle was restored as `alphabet_triangle.c`. The `&` in the old filename (a shell hazard)
  is gone.
- **`starX.c`** no longer prints trailing spaces, and handles odd and even `n`.
- **Robust input everywhere**: `scanf` with no return check was replaced by `read_int()`, which validates input,
  rejects non-numeric and out-of-range values, and handles EOF.
- **Memory/UB safety**: matrices are heap-allocated only after bounds checks and freed in all paths; verified under
  AddressSanitizer and UndefinedBehaviorSanitizer.
- **Repository hygiene**: removed the checked-in Windows binary `waveprint.exe` (regenerate with `make`;
  the restored source is `src/wave_print.c`), added `.gitignore`, normalized CRLF line endings, and added this README.

## License

Released under the MIT License — see [LICENSE](LICENSE).
