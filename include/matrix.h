#ifndef CSS_MATRIX_H
#define CSS_MATRIX_H

#include <stdlib.h>
#include <stdbool.h>

/** @file
 * @brief Defines compressed sparce column (CSC) matrix and some operations on it
 */

/**
 * @brief Structure containing sparce matrix in compressed column
 */
typedef struct {
  char **col_label; /**< Column/node labels */
  size_t *col_pointer; /**< Index of the beginning of column in value/row */
  size_t n_columns; /**< Size of col_pointer array - 1,
                           equal to number of columns */

  float *v; /**< Values/edges weights */

  size_t *row_index; /**< 0-index of row for corresponding value */
  size_t n_values; /**< Size of row_index and v,
                           equal to number of values */
} matrix_t;

/**
 * @brief Creates and allocates space for matrix, filling all values by 0
 * @param n_columns Number of columns to allocate
 * @return pointer to initialized structure
 */
matrix_t *matrix_new(size_t n_columns);

/**
 * @brief Clones matrix into new object
 * @param self Pointer to matrix object to clone
 * @return Cloned object
 */
matrix_t *matrix_copy(const matrix_t *self);

/**
 * @brief Frees matrix
 * @param self Pointer to matrix to free
 */
void matrix_free(matrix_t *self);

/**
 * @brief Inserts new column at index
 * @param self Matrix structure
 * @param index Index of column to insert
 * @param count Number of elements in column
 * @param label Label of column
 *
 * Sets the column label, and register how much values should be allocated
 * to the column. Can be called repeatedly on the same index,
 * the final number of elements will be sum of counts.
 *
 * Label is set only the first time, after, label will be ignored.
 */
void matrix_column_add(matrix_t *self,
    size_t index, size_t count, const char *label);

/**
 * @brief Recalculates column indexes and allocates values
 * @param self Matrix structure
 * @return Calculated total number of values
 *
 * Must be called after all calls of matrix_column_add, and before first
 * matrix_value_add.
 */
size_t matrix_column_finalize(matrix_t *self);


/**
 * @brief Inserts value at given row and column
 * @param self Matrix structure
 * @param row Row in wich value must be inserted
 * @param column Column in which value must be inserted
 * @param value Value to be inserted
 *
 * Can be called repeatedly on same element, each call will add new
 * element with same row index.
 */
void matrix_value_add(matrix_t *self,
    size_t row, size_t column, float value);

/**
 * @brief Applyes matrix on vector res = res + M*v.
 * @param M Matrix
 * @param v Vector
 * @param res Vector where resultat will be placed
 * @param size size of vectors
 *
 * For optimisation reasons, function add Mv to res. Operation is carried on
 * min(nb. of cols, size), all values beyound are considered 0.
 */
void matrix_Mv(const matrix_t *M, const float *v, float *res, size_t size);

/**
 * @brief Applyes matrix on vector res^t = res^t + v^t*M,
 * @param M Matrix
 * @param v Vector
 * @param res Vector where resultat will be placed
 * @param size size of vector
 *
 * For optimisation reasons, function add Mv to res. Operation is carried on
 * min(Nb. rows, size), all values beyound are considered 0.
 */
void matrix_vM(const matrix_t *M, const float *v, float *res, size_t size);

/** @brief Condences matrix combaining duplicated entries based on selected
 * algorythm, matrix is modified in place
 * @param M Matrix
 * @param start_v Starting value before any combination
 * @param comb How to combine duplicated values, if NULL, will just count values
 * @param average If true, combined value will be divided by number
 * of duplicated entries
 */
void matrix_condense(matrix_t *M, float start_v, float (*comb)(float, float), bool average);

#endif // CSS_MATRIX_H
