/** @brief @file main.c */
#include <stdlib.h>
#include <stdint.h>

#include "css_matrix.h"

struct Csc_matrix{
  char **col_label; /**< Column/node labels */
  size_t *col_pointer; /**< Index of the beginning of column in value/row */
  size_t n_colums; /**< Size of col_pointer array,
                           equal to number of columns + 1 */

  char **v_label; /**< Value/edges labels */
  float *v; /**< Values/edges weights */

  size_t *row_index; /**< 0-index of row for corresponding value */
  size_t n_values; /**< Size of row_index and v,
                           equal to number of values */
};

/** Creates and allocates space for matrix
 * The values array will be filled with 0 and row and column
 * arrays will be filled with SIZE_MAX
 */
csc_matrix_t *csc_matrix_new(size_t n_columns, size_t n_values) {
  size_t i;

  /* Test if nb. of columns is not too big */
  assert(n_columns < SIZE_MAX && "Number of columns is too big!");

  csc_matrix_t *matrix = (csc_matrix_t*)malloc(sizeof(csc_matrix_t));
  matrix->n_colums = n_columns + 1;
  matrix->n_values = n_values;

  matrix->col_label = (char**)calloc(matrix->n_colums, sizeof(char*));
  matrix->v_label = (char**)calloc(matrix->n_values, sizeof(char*));
  matrix->v = (float*)calloc(matrix->n_values, sizeof(float));

  matrix->col_pointer = (size_t*)malloc(matrix->n_colums * sizeof(size_t));
  matrix->row_index = (size_t*)malloc(matrix->n_values * sizeof(size_t));

  /* Initializing col and row indexes */
  for (i = 0; i < matrix->n_colums; i++)
    matrix->col_pointer[i] = SIZE_MAX;
  for (i = 0; i < matrix->n_values; i++)
    matrix->row_index[i] = SIZE_MAX;

  return matrix;
}

void csc_matrix_free(csc_matrix_t *self){
  size_t i;

  for (i = 0; i < self->n_colums; i++) free(self->col_label[i]);
  free(self->col_label);
  free(self->col_pointer);

  for (i = 0; i < self->n_values; i++) free(self->v_label[i]);
  free(self->v_label);
  free(self->v);
  free(self->row_index);
}
