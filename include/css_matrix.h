#ifndef CSS_MATRIX_H
#define CSS_MATRIX_H

#include <stdlib.h>
#include <stdbool.h>

/**
 * Defines compressed sparce column (CSC) matrix
 * and operations on such matrix
 */

/** @brief Structure containing sparc matrix in compressed column */
struct Csc_matrix{
  char **col_label; /**< Column/node labels */
  size_t *col_pointer; /**< Index of the beginning of column in value/row */
  size_t n_columns; /**< Size of col_pointer array - 1,
                           equal to number of columns */

  char **v_label; /**< Value/edges labels */
  float *v; /**< Values/edges weights */

  size_t *row_index; /**< 0-index of row for corresponding value */
  size_t n_values; /**< Size of row_index and v,
                           equal to number of values */
};

typedef struct Csc_matrix csc_matrix_t;

/** @brief Creates and allocates space for matrix, filling all values by 0
 * @param n_columns Number of columns to allocate
 * @param[out] pointer to initialized structure
 */
csc_matrix_t *csc_matrix_new(size_t n_columns);

/** @brief Frees matrix */
void csc_matrix_free(csc_matrix_t *self);

/** @brief Inserts new column at index
 * @param self Matrix structure
 * @param index Index of column to insert
 * @param count Number of elements in column
 * @param label Label of column
 */
void csc_matrix_add_column(csc_matrix_t *self,
    size_t index, size_t count, const char *label);

/** @brief Recalculates column indexes and allocates values
 * @param self Matrix structure
 * @param[out] Calculated number of values
 */
size_t csc_matrix_column_finalize(csc_matrix_t *self);


/** @brief Inserts value at given row and column
 *  @param self Matrix structure
 *  @param row Row in wich value must be inserted
 *  @param column Column in which value must be inserted
 *  @param value Value to be inserted
 */
void csc_matrix_add_value(csc_matrix_t *self,
    size_t row, size_t column, float value, const char *label);

/** @brief Creates new vector of given size and fill with provided values
 *  @param size Size of vector to create, must be less than SIZE_MAX
 *  @param value Value to fill newly created vector
 *  @param[out] Pointer to newly created array
 */
float *vector_new(size_t size, float value);

/** @brief Applyes matrix on vector res = Mv,
 *  @param M Matrix
 *  @param v Vector
 *  @param size size of vector
 *  @param[out] Result of operation, same size as v
 */
float *Mv(const csc_matrix_t *M, const float *v, size_t size);

/** @brief Applyes matrix on vector res = v(t)M,
 *  @param M Matrix
 *  @param v Vector
 *  @param size size of vector
 *  @param[out] Result of operation, same size as v
 */
float *vM(const csc_matrix_t *M, const float *v, size_t size);

/** @brief Mask vector by other vector, vector is modified in place
 *  @param v Vector to mask
 *  @param mask Mask, if NULL, no masking is done
 *  @param size Size of vector and mask
 */
void mask(float *v, const float *mask, size_t size);

/** @brief Set values of vector to value considering mask
 *  @param v Vector to mask
 *  @param mask Mask, if NULL, no masking is done
 *  @param value Value to set
 *  @param size Size of vector and mask
 */
void set(float *v, const float *mask, float value, size_t size);

/** @brief Creates a new mask selecting elements equal to value
 *  @param v Vector to mask
 *  @param value Value to create mask
 *  @param size Size of vector and mask
 *  @param[out] Resulting mask
 */
float *mask_eq(const float *v, float value, size_t size);

/** @brief Creates a new mask selecting elements greater or equal to value
 *  @param v Vector to mask
 *  @param value Value to create mask
 *  @param size Size of vector and mask
 *  @param[out] Resulting mask
 */
float *mask_ge(const float *v, float value, size_t size);

/** @brief Creates a new mask selecting elements less or equal to value
 *  @param v Vector to mask
 *  @param value Value to create mask
 *  @param size Size of vector and mask
 *  @param[out] Resulting mask
 */
float *mask_le(const float *v, float value, size_t size);

/** @brief Creates a new mask selecting elements greater to value
 *  @param v Vector to mask
 *  @param value Value to create mask
 *  @param size Size of vector and mask
 *  @param[out] Resulting mask
 */
float *mask_gt(const float *v, float value, size_t size);

/** @brief Creates a new mask selecting elements less to value
 *  @param v Vector to mask
 *  @param value Value to create mask
 *  @param size Size of vector and mask
 *  @param[out] Resulting mask
 */
float *mask_lt(const float *v, float value, size_t size);

/** @brief Returns minimum value of vector, considering mask
 *  @param v Vector
 *  @param mask Mask, if NULL, global minimum returned
 *  @param size Size of vector and mask
 */
float min(const float *v, const float *mask, size_t size);

/** @brief Returns maximum value of vector considering mask
 *  @param v Vector
 *  @param mask Mask, if NULL, global maximum returned
 *  @param size Size of vector and mask
 */
float max(const float *v, const float *mask, size_t size);

/** @brief Counts non-zero values in vector considering mask
 *  @param v Vector
 *  @param mask Mask, if NULL, global count returned
 *  @param size Size of vector and mask
 */
size_t nnz(const float *v, const float *mask, size_t size);

/** @brief True if there's at least 1 non 0 element, considering mask
 *  @param v Vector
 *  @param mask Mask, if NULL, global count returned
 *  @param size Size of vector and mask
 */
bool any(const float *v, const float *mask, size_t size);
#endif // CSS_MATRIX_H
