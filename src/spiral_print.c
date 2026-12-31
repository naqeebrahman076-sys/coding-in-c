/* Print a matrix in clockwise spiral order, visiting every element exactly once. */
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
    puts("Spiral order:");
    matrix_print_spiral(&m);
    matrix_free(&m);
    return EXIT_SUCCESS;
}
