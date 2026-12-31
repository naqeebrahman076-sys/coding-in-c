/* Print an alphabet triangle: row i contains the first i capital letters. */
#include "util.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    if (read_int("Enter number of rows: ", 1, 26, &n) != 0) {
        fprintf(stderr, "Error: invalid number of rows (expected 1..26).\n");
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            putchar('A' + j);
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
