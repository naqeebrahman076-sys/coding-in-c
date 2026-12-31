/* Print a matrix in wave order: columns top-to-bottom, then bottom-to-top,
 * alternating direction with each column.
 * Restores the source for the previously checked-in waveprint.exe binary. */
#include "util.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Matrix m;
    int rows, cols;

    if (read_int("Enter number of rows: ", 1, MAX_DIM, &rows) != 0 ||
        read_int("Enter number of columns: ", 1, MAX_DIM, &cols) != 0) {
        fprintf(stderr, "Error: invalid dimensions (expected 1..%d).\n", MAX_DIM);
        return EXIT_FAILURE;
    }
    if (matrix_alloc(&m, rows, cols) != 0) {
        fprintf(stderr, "Error: could not allocate matrix.\n");
        return EXIT_FAILURE;
    }
    if (matrix_read(&m) != 0) {
        fprintf(stderr, "Error: invalid matrix element.\n");
        matrix_free(&m);
        return EXIT_FAILURE;
    }

    puts("Matrix:");
    matrix_print(&m);
    puts("Wave order:");
    matrix_print_wave(&m);
    matrix_free(&m);
    return EXIT_SUCCESS;
}
