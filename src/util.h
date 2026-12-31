#ifndef CODING_IN_C_UTIL_H
#define CODING_IN_C_UTIL_H

/* Bounds keep stack/heap usage small and predictable for interactive programs. */
#define MAX_DIM 100
#define MAX_ROWS 100

/* A row-major, heap-allocated matrix of ints. */
typedef struct {
    int rows;
    int cols;
    int *data;
} Matrix;

/* Print `prompt` and read one integer in [min, max].
 * Returns 0 on success, -1 on EOF or malformed/out-of-range input. */
int read_int(const char *prompt, int min, int max, int *out);

/* Allocate a rows x cols matrix (all elements zero-initialised).
 * Returns 0 on success, -1 on invalid dimensions or allocation failure. */
int matrix_alloc(Matrix *m, int rows, int cols);
void matrix_free(Matrix *m);
int matrix_get(const Matrix *m, int row, int col);

/* Read every element of m from stdin. Returns 0 on success, -1 on failure. */
int matrix_read(Matrix *m);
void matrix_print(const Matrix *m);

/* Print traversals as one line of space-separated values, with no trailing space. */
void matrix_print_snake(const Matrix *m);
void matrix_print_spiral(const Matrix *m);
void matrix_print_wave(const Matrix *m);

#endif /* CODING_IN_C_UTIL_H */
