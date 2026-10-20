/** @brief @file css_matrix.c */
#include <stdlib.h>
#include <stdint.h>
/*#include <float.h>  */
#include <math.h>  /* depricated sice C23 */
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>

#include "matrix.h"
#include "vector.h"


/* Creates and allocates space for matrix columns
 * The column indexes will be filled with with SIZE_MAX
 * Values and rows arrays will be set to NULL
 */
matrix_t *matrix_new(size_t n_columns) {
  size_t n_elem = n_columns + 1;

  /* Test if nb. of columns is not too big */
  assert(n_elem < SIZE_MAX && "Number of columns is too big!");

  matrix_t *matrix = (matrix_t*)malloc(sizeof(matrix_t));
  printf("Initializing new matrix with %lu columns at %p\n",
      n_columns, matrix);

  matrix->n_columns = n_columns;
  matrix->n_values = 0;


  matrix->col_label = (char**)calloc(n_elem, sizeof(char*));
  matrix->v = NULL;

  matrix->col_pointer = (size_t*)calloc(n_elem, sizeof(size_t));
  matrix->row_index = NULL;

  return matrix;
}

void matrix_free(matrix_t *self){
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

  free(self->v);
  free(self->row_index);
  free(self);
}

/** Inserts new column at index, verifying that column wasn't
 * inserted yet
*/
void matrix_column_add(matrix_t *self,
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
size_t matrix_column_finalize(matrix_t *self) {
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
  self->v = (float*)malloc(self->n_values * sizeof(float));
  self->row_index = (size_t*)malloc(self->n_values * sizeof(size_t));
  for (size_t i = 0; i < self->n_values; i++) {
    self->row_index[i] = SIZE_MAX;
    self->v[i] = 0.;
  }

  return self->n_values;
}

/** Inserts value at given row and column
 */
void matrix_value_add(matrix_t *self,
    size_t row, size_t column, float value){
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
}


void matrix_Mv(const matrix_t *M, const float *v, float *res, size_t size){
  size_t i_start, i_end, index, row;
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
}

void matrix_vM(const matrix_t *M, const float *v, float *res, size_t size) {
  size_t i_start, i_end, index, row;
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
}
