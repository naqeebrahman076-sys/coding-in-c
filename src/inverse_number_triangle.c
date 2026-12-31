/* Print an inverse number triangle: row i contains 1, 2, ..., n + 1 - i. */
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
        for (int j = 1; j <= n + 1 - i; ++j) {
            printf("%s%d", j > 1 ? " " : "", j);
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
