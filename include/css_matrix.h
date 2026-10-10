#ifndef CSS_MATRIX_H
#define CSS_MATRIX_H

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

/**
 * Defines compressed sparce column (CSC) matrix
 * and operations on such matrix
 */

/** @brief Structure containing sparc matrix in compressed column */
struct Csc_matrix;  
typedef struct Csc_matrix csc_matrix_t;

/** @brief Creates and allocates space for matrix, filling all values by 0
 * @param n_columns Number of columns to allocate
 * @param n_values Number of values to allocate
 * @param[out] pointer to initialized structure
 */
csc_matrix_t *csc_matrix_new(size_t n_columns, size_t n_values);

/** @brief Frees matrix */
void csc_matrix_free(csc_matrix_t *self);

/* Inserts new column at index */
void csc_matrix_add_column(csc_matrix_t *self,
    size_t index, size_t count, const char *label);

/* Recalculates column indexes and verifies integrity */
void csc_matrix_column_finalize(csc_matrix_t *self);


/* Inserts value at given row and column */
void csc_matrix_add_value(csc_matrix_t *self,
    size_t row, size_t column, float value);

/* Creates new vector of given size and fill with provided values */
float *vector_new(size_t size, float value);

/* Applyes matrix on vector res = Mv,
 * n_cols is assumed to be equal to size of vector */
float *Mv(const csc_matrix_t *M, const float *v);

/* Applyes matrix on transposed vector res = v(t)M,
 * n_cols is assumed to be equal to size of vector */
float *vM(const csc_matrix_t *M, const float *v);

/* Mask vector by other vector, vector is modified in place*/
void mask(float *v, const float *mask, size_t size);

#endif // CSS_MATRIX_H
