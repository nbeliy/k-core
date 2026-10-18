/** @brief @file css_matrix.c */
#include <stdlib.h>
#include <stdint.h>
/*#include <float.h>  */
#include <math.h>  /* depricated sice C23 */
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#include "css_matrix.h"


/** Creates and allocates space for matrix columns
 * The column indexes will be filled with with SIZE_MAX
 * Values and rows arrays will be set to NULL
 */
csc_matrix_t *csc_matrix_new(size_t n_columns) {
  size_t n_elem = n_columns + 1;

  /* Test if nb. of columns is not too big */
  assert(n_elem < SIZE_MAX && "Number of columns is too big!");

  csc_matrix_t *matrix = (csc_matrix_t*)malloc(sizeof(csc_matrix_t));
  printf("Initializing new matrix with %lu columns at %p\n",
      n_columns, matrix);

  matrix->n_columns = n_columns;
  matrix->n_values = 0;


  matrix->col_label = (char**)calloc(n_elem, sizeof(char*));
  matrix->v_label = NULL;
  matrix->v = NULL;

  matrix->col_pointer = (size_t*)calloc(n_elem, sizeof(size_t));
  matrix->row_index = NULL;

  return matrix;
}

void csc_matrix_free(csc_matrix_t *self){
  size_t i;

  if (self == NULL)
    return;

  printf("Freing matrix at %p\n", self);

  if (self->col_label) {
    for (i = 0; i < (self->n_columns + 1); i++)
      free(self->col_label[i]);
    free(self->col_label);
  }
  free(self->col_pointer);

  if (self->v_label) {
    for (i = 0; i < self->n_values; i++)
      free(self->v_label[i]);
    free(self->v_label);
  }
  free(self->v);
  free(self->row_index);
  free(self);
}

/** Inserts new column at index, verifying that column wasn't
 * inserted yet
*/
void csc_matrix_add_column(csc_matrix_t *self,
    size_t index, size_t count, const char *label) {

  size_t values = self->n_values + count;

  assert(self->v == NULL && "Columns already has been initialized!");
  assert(index < self->n_columns && "Column index out of range!");

  if (label && (self->col_label[index] == NULL)) {
    size_t n = strlen(label) + 1;
    char* str = (char*)malloc(n * sizeof(char));
    memcpy(str, label, n);
    self->col_label[index] = str;
  }
  self->col_pointer[index] += count;
  self->n_values = values;
}

/** Recalculates column indexes and allocates values arrays.
 * Must be called after initializing all columns
 */
size_t csc_matrix_column_finalize(csc_matrix_t *self) {
  printf("Finalizing matrix at %p with %lu columns and %lu values\n",
      self, self->n_columns, self->n_values);
  size_t sum = self->n_values;

  for (size_t i = self->n_columns; i > 0; i--) {
    sum -= self->col_pointer[i];
    self->col_pointer[i] = sum;
  }
  sum -= self->col_pointer[0];
  self->col_pointer[0] = sum;
  assert(sum == 0 && "Unexpected total number of values!");

  /* Allocating rows and values arrays */
  self->v_label = (char**)malloc(self->n_values * sizeof(char*));
  self->v = (float*)malloc(self->n_values * sizeof(float));
  self->row_index = (size_t*)malloc(self->n_values * sizeof(size_t));
  for (size_t i = 0; i < self->n_values; i++) {
    self->row_index[i] = SIZE_MAX;
    self->v[i] = 0.;
    self->v_label[i] = NULL;
  }

  return self->n_values;
}

/** Inserts value at given row and column
 */
void csc_matrix_add_value(csc_matrix_t *self,
    size_t row, size_t column, float value, const char *label){
  size_t index, i_start, i_end;
  bool placed = false;

  assert(column < self->n_columns && "Column index out of range");
  i_start = self->col_pointer[column];
  i_end = self->col_pointer[column + 1];
  assert(i_start <= i_end && "Column pointer end before start!");

  for (index = i_start; (index < i_end) && (!placed); index++) {
    if (self->row_index[index] == SIZE_MAX) {
      placed = true;
      self->v[index] = value;
      self->row_index[index] = row;
    } else if (self->row_index[index] == row) {
      placed = true;
      self->v[index] += value;
    }
  }
  assert(placed && "Coudn't place value, no rows aviable!");

  /* Add value index if it hasn't been defined */
  if (label && (self->v_label[index] == NULL)) {
    size_t n = strlen(label) + 1;
    char* str = (char*)malloc(n * sizeof(char));
    memcpy(str, label, n);
    self->v_label[index] = str;
  }
}

/** Creates new vector of given size and fill with provided values
 */
float *vector_new(size_t size, float value) {
  assert(size < SIZE_MAX && "Vector size must be less than SIZE_MAX!");
  if (value == 0)
    return (float*)calloc(size, sizeof(float*));

  float *vec = (float*)malloc(size * sizeof(float*));
  for (size_t i = 0; i < size; i++)
    vec[i] = value;
  return vec;
}

/** Applyes matrix on vector res = Mv,
 * If vector and number of columns mismatch, missing elementsare assumed to be 0.
 * Result will be of same size as vector
 */
float *Mv(const csc_matrix_t *M, const float *v, size_t size) {
  size_t i_start, i_end, index, row;
  float *res = vector_new(size, 0);
  for (size_t col = 0;
       (col <= M->n_columns) && (col < size);
       col++){
    i_start = M->col_pointer[col];
    i_end = M->col_pointer[col+1];
    for (index = i_start; index < i_end; index++){
      row = M->row_index[index];
      res[row] += v[col] * M->v[index];
    }
  }
  return res;
}

/** Applyes matrix on vector res = v(t)M,
 * If vector and number of rows mismatch, missing elementsare assumed to be 0.
 * Result will be of same size as vector
 */
float *vM(const csc_matrix_t *M, const float *v, size_t size) {
  size_t i_start, i_end, index, row;
  float *res = vector_new(size, 0);
  for (size_t col = 0; col < M->n_columns; col++){
    i_start = M->col_pointer[col];
    i_end = M->col_pointer[col+1];
    for (index = i_start; index < i_end; index++){
      row = M->row_index[index];
      if (row < size) {
        res[col] += v[row] * M->v[index];
      }
    }
  }
  return res;
}

/** Mask vector by other vector, vector is modified in place
 *  Vector and mask are assumed of the same size
 */
void mask(float *v, const float *mask, size_t size) {
  if (mask == NULL) return;

  for (size_t i = 0; i < size; i++)
    if (mask[i] == 0) v[i] = 0;
}

/** Set values of vector to value considering mask
 */
void set(float *v, const float *mask, float value, size_t size) {
  for (size_t i = 0; i < size; i++) {
    if (!mask)
      v[i] = value;
    else if (mask[i])
      v[i] = value;
  }
}

/** Creates a new mask selecting elements equal to value
 */
float *mask_eq(const float *v, float value, size_t size){
  float *mask = vector_new(size, 0);
  for (size_t i = 0; i < size; i++)
    if (v[i] == value) mask[i] = 1;
  return mask;
}

/** Creates a new mask selecting elements less or equal to value
 */
float *mask_le(const float *v, float value, size_t size){
  float *mask = vector_new(size, 0);
  for (size_t i = 0; i < size; i++)
    if (v[i] <= value) mask[i] = 1;
  return mask;
}

/** Creates a new mask selecting elements greater or equal to value
 */
float *mask_ge(const float *v, float value, size_t size){
  float *mask = vector_new(size, 0);
  for (size_t i = 0; i < size; i++)
    if (v[i] >= value) mask[i] = 1;
  return mask;
}

/** Creates a new mask selecting elements less or equal to value
 */
float *mask_lt(const float *v, float value, size_t size){
  float *mask = vector_new(size, 0);
  for (size_t i = 0; i < size; i++)
    if (v[i] < value) mask[i] = 1;
  return mask;
}

/** Creates a new mask selecting elements greater or equal to value
 */
float *mask_gt(const float *v, float value, size_t size){
  float *mask = vector_new(size, 0);
  for (size_t i = 0; i < size; i++)
    if (v[i] > value) mask[i] = 1;
  return mask;
}

/** Returns minimum value of vector, considering mask
 */
float min(const float *v, const float *mask, size_t size){
  float res = INFINITY;
  for (size_t i = 0; i < size; i++) {
    if ((!mask || (mask[i])) && (v[i] < res))
      res = v[i];
  }
  return res;
}

/** Returns maximum value of vector, considering mask
 */
float max(const float *v, const float *mask, size_t size){
  float res = -INFINITY;
  for (size_t i = 0; i < size; i++) {
    if ((!mask || (mask[i])) && (v[i] > res))
      res = v[i];
  }
  return res;
}

/** Counts non-zero values in vector considering mask
 */
size_t nnz(const float *v, const float *mask, size_t size) {
  size_t res = 0;
  for (size_t i = 0; i < size; i++) {
    if ((!mask || (mask[i])) && (v[i] != 0))
      res += 1;
  }
  return res;
}

/** True if there's at least 1 non 0 element, considering mask
 */
bool any(const float *v, const float *mask, size_t size) {
  for (size_t i = 0; i < size; i++) {
    if ((!mask || (mask[i])) && (v[i] != 0))
      return true;
  }
  return false;
}
