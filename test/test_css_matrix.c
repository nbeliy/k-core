#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "matrix.h"
#include "vector.h"

int main() {

  /* Creating 3x3 matrix */
  printf("->Testing on dense matrix\n");
  matrix_t *matrix = matrix_new(3);
  for (size_t i = 0; i < 4; i++) {
    printf("counts values %lu:", i);
    assert(matrix->col_pointer[i] == 0);
    printf(" passed\n");
  };

  printf("-->Testing column declaration\n");
  matrix_column_add(matrix, 0, 3, "A");
  matrix_column_add(matrix, 1, 2, "B");
  matrix_column_add(matrix, 1, 1, "B1");
  matrix_column_add(matrix, 2, 1, NULL);
  matrix_column_add(matrix, 2, 1, NULL);
  matrix_column_add(matrix, 2, 1, NULL);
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
  matrix_column_finalize(matrix);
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
    printf(" passed\n");
  };

  printf("-->Testing value initialization\n");
  for (size_t row = 0; row < 3; row++){
    for (size_t col = 0; col < 3; col++){
      float val = 3.*row + col;
      printf("insert (%lu, %lu) = %f:", row, col, val);
      matrix_value_add(matrix, row, col, val);
      for (size_t i = 0; i < 9; i++)
      assert(matrix->v[3*col + row] == val);
      printf(" passed\n");
    }
  }

  /* testing vectors */
  float *v1 = vector_new(3, 0);
  float *res = vector_new(3, 0);
  v1[0] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);

  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 0);
  assert(res[1] == 3);
  assert(res[2] == 6);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 1);
  assert(res[1] == 4);
  assert(res[2] == 7);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 2);
  assert(res[1] == 5);
  assert(res[2] == 8);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 3);
  assert(res[1] == 12);
  assert(res[2] == 21);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 0;
  v1[2] = 0;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 0);
  assert(res[1] == 1);
  assert(res[2] == 2);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 1;
  v1[2] = 0;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 3);
  assert(res[1] == 4);
  assert(res[2] == 5);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 6);
  assert(res[1] == 7);
  assert(res[2] == 8);
  printf(" passed\n");

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  printf("testing (%f, %f, %f):", v1[0], v1[1], v1[2]);
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 9);
  assert(res[1] == 12);
  assert(res[2] == 15);
  printf(" passed\n");

  free(res);
  free(v1);
  matrix_free(matrix);

  printf("Testing sparse matrix\n");
  matrix = matrix_new(9);
  matrix_column_add(matrix, 1, 3, "A");
  matrix_column_add(matrix, 4, 3, "B");
  matrix_column_add(matrix, 7, 3, NULL);
  printf("number of columns:");
  assert(matrix->n_columns == 9);
  printf(" passed\n");
  printf("number of values: ");
  assert(matrix->n_values == 9);
  printf(" passed\n");
  matrix_column_finalize(matrix);

  for (size_t i = 0; i < 9; i++) {
    printf("row allocated %lu:", i);
    assert(matrix->row_index[i] == SIZE_MAX);
    assert(matrix->v[i] == 0);
    printf(" passed\n");
  };

  float val = 1;
  for (size_t col = 1; col < 9; col +=3){
    for (size_t row = 1; row < 9; row+=3){
      matrix_value_add(matrix, row, col, val);
      printf("insert (%lu, %lu) = %f:", row, col, val);
      assert(matrix->v[(col - 1) + row / 3] == val);
      printf(" passed\n");
      val *=2;
    }
  }

  /* testing vectors */
  v1 = vector_new(9, 1);
  res = vector_new(9, 0);
  printf("testing (1) x9:");
  matrix_Mv(matrix, v1, res, 9);
  assert(res[0] == 0);
  assert(res[1] == 73);
  assert(res[2] == 0);
  assert(res[3] == 0);
  assert(res[4] == 146);
  assert(res[5] == 0);
  assert(res[6] == 0);
  assert(res[7] == 292);
  assert(res[8] == 0);
  printf(" passed\n");

  vec_set(res, NULL, 0, 9);
  printf("testing (1)Tx9: ");
  matrix_vM(matrix, v1, res, 9);
  assert(res[0] == 0);
  assert(res[1] == 7);
  assert(res[2] == 0);
  assert(res[3] == 0);
  assert(res[4] == 56);
  assert(res[5] == 0);
  assert(res[6] == 0);
  assert(res[7] == 448);
  assert(res[8] == 0);
  printf(" passed\n");

  matrix_free(matrix);
  free(res);
  free(v1);
}
