/* Read a 2D array of user-chosen dimensions and print it back. */
#include "util.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Matrix m;

    if (read_int("Enter number of rows: ", 1, MAX_DIM, &m.rows) != 0 ||
        read_int("Enter number of columns: ", 1, MAX_DIM, &m.cols) != 0) {
        fprintf(stderr, "Error: invalid dimensions (expected 1..%d).\n", MAX_DIM);
        return EXIT_FAILURE;
    }
    if (matrix_alloc(&m, m.rows, m.cols) != 0) {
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
    matrix_free(&m);
    return EXIT_SUCCESS;
}
