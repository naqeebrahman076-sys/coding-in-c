/* Print an X made of '*' inside an n x n grid. Trailing spaces are omitted. */
#include "util.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    if (read_int("Enter number of rows: ", 1, MAX_ROWS, &n) != 0) {
        fprintf(stderr, "Error: invalid number of rows (expected 1..%d).\n", MAX_ROWS);
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= n; ++i) {
        int last = i > n + 1 - i ? i : n + 1 - i;
        for (int j = 1; j <= last; ++j) {
            putchar(j == i || j == n + 1 - i ? '*' : ' ');
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
