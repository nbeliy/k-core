#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "css_matrix.h"

int main() {

  /* Creating 3x3 matrix */
  printf("->Testing on dense matrix\n");
  csc_matrix_t *matrix = csc_matrix_new(3);
  for (size_t i = 0; i < 4; i++) {
    printf("counts values %lu:", i);
    assert(matrix->col_pointer[i] == 0);
    printf(" passed\n");
  };

  printf("-->Testing column declaration\n");
  csc_matrix_add_column(matrix, 0, 3, "A");
  csc_matrix_add_column(matrix, 1, 2, "B");
  csc_matrix_add_column(matrix, 1, 1, "B1");
  csc_matrix_add_column(matrix, 2, 1, NULL);
  csc_matrix_add_column(matrix, 2, 1, NULL);
  csc_matrix_add_column(matrix, 2, 1, NULL);
  printf("number of columns:");
  assert(matrix->n_columns == 3);
  printf(" passed\n");
  printf("number of values: ");
  assert(matrix->n_values == 9);
  printf(" passed\n");
  for (size_t i = 0; i < 3; i++) {
    printf("counts values %lu:", i);
    assert(matrix->col_pointer[i] == 3);
    printf(" passed\n");
  };
  printf("counts values %d:", 3);
  assert(matrix->col_pointer[3] == 0);
  printf(" passed\n");

  printf("-->Testing column initialization\n");
  csc_matrix_column_finalize(matrix);
  for (size_t i = 0; i < 3; i++) {
    printf("counts values %lu:", i);
    assert(matrix->col_pointer[i] == i * 3);
    printf(" passed\n");
  };
  printf("counts values %d:", 3);
  assert(matrix->col_pointer[3] == 9);
  assert(matrix->n_values == 9);
  printf(" passed\n");

  printf("--->Testing values allocation\n");
  for (size_t i = 0; i < 9; i++) {
    printf("row allocated %lu:", i);
    assert(matrix->row_index[i] == SIZE_MAX);
    assert(matrix->v[i] == 0.);
    assert(matrix->v_label[i] == NULL);
    printf(" passed\n");
  };

  printf("-->Testing value initialization\n");
  for (size_t row = 0; row < 3; row++){
    for (size_t col = 0; col < 3; col++){
      float val = 3.*row + col;
      printf("insert (%lu, %lu) = %f:", row, col, val);
      csc_matrix_add_value(matrix, row, col, val, NULL);
      for (size_t i = 0; i < 9; i++)
      assert(matrix->v[3*col + row] == val);
      printf(" passed\n");
    }
  }

  /* testing vectors */
  float *v1 = vector_new(3, 0);
  v1[0] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  float *v = Mv(matrix, v1, 3);
  assert(v[0] == 0);
  assert(v[1] == 3);
  assert(v[2] == 6);
  printf(" passed\n");
  free(v);

  v1[0] = 0;
  v1[1] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = Mv(matrix, v1, 3);
  assert(v[0] == 1);
  assert(v[1] == 4);
  assert(v[2] == 7);
  printf(" passed\n");
  free(v);

  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = Mv(matrix, v1, 3);
  assert(v[0] == 2);
  assert(v[1] == 5);
  assert(v[2] == 8);
  printf(" passed\n");
  free(v);

  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = Mv(matrix, v1, 3);
  assert(v[0] == 3);
  assert(v[1] == 12);
  assert(v[2] == 21);
  printf(" passed\n");
  free(v);

  v1[0] = 1;
  v1[1] = 0;
  v1[2] = 0;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = vM(matrix, v1, 3);
  assert(v[0] == 0);
  assert(v[1] == 1);
  assert(v[2] == 2);
  printf(" passed\n");
  free(v);

  v1[0] = 0;
  v1[1] = 1;
  v1[2] = 0;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = vM(matrix, v1, 3);
  assert(v[0] == 3);
  assert(v[1] == 4);
  assert(v[2] == 5);
  printf(" passed\n");
  free(v);

  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = vM(matrix, v1, 3);
  assert(v[0] == 6);
  assert(v[1] == 7);
  assert(v[2] == 8);
  printf(" passed\n");
  free(v);

  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  v = vM(matrix, v1, 3);
  assert(v[0] == 9);
  assert(v[1] == 12);
  assert(v[2] == 15);
  printf(" passed\n");
  free(v);
  csc_matrix_free(matrix);

  printf("Testing sparse matrix\n");
  matrix = csc_matrix_new(9);
  csc_matrix_add_column(matrix, 1, 3, "A");
  csc_matrix_add_column(matrix, 4, 3, "B");
  csc_matrix_add_column(matrix, 7, 3, NULL);
  printf("number of columns:");
  assert(matrix->n_columns == 9);
  printf(" passed\n");
  printf("number of values: ");
  assert(matrix->n_values == 9);
  printf(" passed\n");
  csc_matrix_column_finalize(matrix);

  for (size_t i = 0; i < 9; i++) {
    printf("row allocated %lu:", i);
    assert(matrix->row_index[i] == SIZE_MAX);
    assert(matrix->v[i] == 0);
    assert(matrix->v_label[i] == NULL);
    printf(" passed\n");
  };

  float val = 1;
  for (size_t col = 1; col < 9; col +=3){
    for (size_t row = 1; row < 9; row+=3){
      csc_matrix_add_value(matrix, row, col, val, NULL);
      printf("insert (%lu, %lu) = %f:", row, col, val);
      assert(matrix->v[(col - 1) + row / 3] == val);
      printf(" passed\n");
      val *=2;
    }
  }

  /* testing vectors */
  v1 = vector_new(9, 1);
  printf("testing (1) x9:");
  v = Mv(matrix, v1, 9);
  assert(v[0] == 0);
  assert(v[1] == 73);
  assert(v[2] == 0);
  assert(v[3] == 0);
  assert(v[4] == 146);
  assert(v[5] == 0);
  assert(v[6] == 0);
  assert(v[7] == 292);
  assert(v[8] == 0);
  printf(" passed\n");
  free(v);

  printf("testing (1)Tx9:\n");
  v = vM(matrix, v1, 9);
  assert(v[0] == 0);
  assert(v[1] == 7);
  assert(v[2] == 0);
  assert(v[3] == 0);
  assert(v[4] == 56);
  assert(v[5] == 0);
  assert(v[6] == 0);
  assert(v[7] == 448);
  assert(v[8] == 0);
  printf(" passed\n");
  free(v);

  csc_matrix_free(matrix);
}
