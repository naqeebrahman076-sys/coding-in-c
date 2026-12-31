#include "util.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_separated(int value, int *count)
{
    if (*count > 0) {
        putchar(' ');
    }
    printf("%d", value);
    ++*count;
}

int read_int(const char *prompt, int min, int max, int *out)
{
    char line[256];
    char *end = NULL;
    long value;

    if (prompt != NULL) {
        fputs(prompt, stdout);
        fflush(stdout);
    }
    if (fgets(line, sizeof line, stdin) == NULL) {
        return -1;
    }

    /* Reject overlong lines instead of silently reading only the first 255 chars. */
    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard */
        }
        return -1;
    }

    value = strtol(line, &end, 10);
    while (*end != '\0' && isspace((unsigned char)*end)) {
        ++end;
    }
    if (end == line || *end != '\0' || value < min || value > max) {
        return -1;
    }

    *out = (int)value;
    return 0;
}

int matrix_alloc(Matrix *m, int rows, int cols)
{
    if (m == NULL || rows < 1 || rows > MAX_DIM || cols < 1 || cols > MAX_DIM) {
        return -1;
    }

    m->rows = rows;
    m->cols = cols;
    m->data = calloc((size_t)rows * (size_t)cols, sizeof *m->data);
    return m->data == NULL ? -1 : 0;
}

void matrix_free(Matrix *m)
{
    if (m != NULL) {
        free(m->data);
        m->data = NULL;
        m->rows = 0;
        m->cols = 0;
    }
}

int matrix_get(const Matrix *m, int row, int col)
{
    return m->data[row * m->cols + col];
}

int matrix_read(Matrix *m)
{
    for (int r = 0; r < m->rows; ++r) {
        for (int c = 0; c < m->cols; ++c) {
            printf("Enter element [%d][%d]: ", r, c);
            if (read_int(NULL, -1000000, 1000000, &m->data[r * m->cols + c]) != 0) {
                return -1;
            }
        }
    }
    return 0;
}

void matrix_print(const Matrix *m)
{
    int width = 1;

    for (int i = 0; i < m->rows * m->cols; ++i) {
        int w = snprintf(NULL, 0, "%d", m->data[i]);
        if (w > width) {
            width = w;
        }
    }

    for (int r = 0; r < m->rows; ++r) {
        for (int c = 0; c < m->cols; ++c) {
            if (c > 0) {
                putchar(' ');
            }
            printf("%*d", width, matrix_get(m, r, c));
        }
        putchar('\n');
    }
}

void matrix_print_snake(const Matrix *m)
{
    int count = 0;

    for (int r = 0; r < m->rows; ++r) {
        if (r % 2 == 0) {
            for (int c = 0; c < m->cols; ++c) {
                print_separated(matrix_get(m, r, c), &count);
            }
        } else {
            for (int c = m->cols - 1; c >= 0; --c) {
                print_separated(matrix_get(m, r, c), &count);
            }
        }
    }
    putchar('\n');
}

void matrix_print_spiral(const Matrix *m)
{
    int top = 0;
    int bottom = m->rows - 1;
    int left = 0;
    int right = m->cols - 1;
    int count = 0;

    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; ++c) {
            print_separated(matrix_get(m, top, c), &count);
        }
        ++top;

        for (int r = top; r <= bottom; ++r) {
            print_separated(matrix_get(m, r, right), &count);
        }
        --right;

        if (top <= bottom) {
            for (int c = right; c >= left; --c) {
                print_separated(matrix_get(m, bottom, c), &count);
            }
            --bottom;
        }

        if (left <= right) {
            for (int r = bottom; r >= top; --r) {
                print_separated(matrix_get(m, r, left), &count);
            }
            ++left;
        }
    }
    putchar('\n');
}

void matrix_print_wave(const Matrix *m)
{
    int count = 0;

    for (int c = 0; c < m->cols; ++c) {
        if (c % 2 == 0) {
            for (int r = 0; r < m->rows; ++r) {
                print_separated(matrix_get(m, r, c), &count);
            }
        } else {
            for (int r = m->rows - 1; r >= 0; --r) {
                print_separated(matrix_get(m, r, c), &count);
            }
        }
    }
    putchar('\n');
}
