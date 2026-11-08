#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

#include "matrix.h"
#include "vector.h"


float comb_sum(float a, float b) {
  return a + b;
}

void test_condense(matrix_t *matrix) {
  matrix_t *mat2 = matrix_copy(matrix);
  matrix_condense(mat2, 0, NULL, false);

  assert(mat2->n_values == 8);
  float ref[8] = {1, 2, 1, 2, 2, 3, 3, 3};
  assert(vec_eq(ref, mat2->v, NULL, 8));
  matrix_free(mat2);

  mat2 = matrix_copy(matrix);
  matrix_condense(mat2, 0, NULL, true);
  vec_set(ref, NULL, 1, 8);
  assert(vec_eq(ref, mat2->v, NULL, 8));
  matrix_free(mat2);

  mat2 = matrix_copy(matrix);
  matrix_condense(mat2, 0, &comb_sum, false);
  float ref2[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  assert(vec_eq(ref2, mat2->v, NULL, 8));
  matrix_free(mat2);

  mat2 = matrix_copy(matrix);
  matrix_condense(mat2, 0, &comb_sum, true);
  float ref3[8] = {1, 1, 3, 2, 2.5, 2, 7./3., 8./3.};
  assert(vec_eq(ref3, mat2->v, NULL, 8));
  matrix_free(mat2);
}

void test_copy(matrix_t *matrix) {
  matrix_t *mat2 = matrix_copy(matrix);

  assert(mat2->n_columns == matrix->n_columns);
  assert(mat2->n_values == matrix->n_values);

  for (size_t i = 0; i < mat2->n_columns; i++) {
    if (matrix->col_label[i]) {
      assert(mat2->col_label[i]
          && strcmp(mat2->col_label[i],
                    matrix->col_label[i]) == 0);
    }
    else
      assert(mat2->col_label[i] == NULL);
  }
  assert(vec_eq(matrix->v, mat2->v, NULL, mat2->n_values));

  for (size_t i = 0; i < matrix->n_values; i++) {
    assert(matrix->row_index[i] == mat2->row_index[i]);
  }

  for (size_t i = 0; i <= matrix->n_columns; i++)
    assert(matrix->col_pointer[i] == mat2->col_pointer[i]);

  matrix_free(mat2);
}


int main() {

  /* Creating 3x3 matrix */
  matrix_t *matrix = matrix_new(3);
  for (size_t i = 0; i < 4; i++) {
    assert(matrix->col_pointer[i] == 0);
  };

  matrix_column_add(matrix, 0, 3, "A");
  matrix_column_add(matrix, 1, 2, "B");
  matrix_column_add(matrix, 1, 1, "B1");
  matrix_column_add(matrix, 2, 1, NULL);
  matrix_column_add(matrix, 2, 1, NULL);
  matrix_column_add(matrix, 2, 1, NULL);
  assert(matrix->n_columns == 3);
  assert(matrix->n_values == 9);
  for (size_t i = 0; i < 3; i++) {
    assert(matrix->col_pointer[i] == 3);
  };
  assert(matrix->col_pointer[3] == 0);

  matrix_column_finalize(matrix);
  for (size_t i = 0; i < 3; i++) {
    assert(matrix->col_pointer[i] == i * 3);
  };
  assert(matrix->col_pointer[3] == 9);
  assert(matrix->n_values == 9);

  for (size_t i = 0; i < 9; i++) {
    assert(matrix->row_index[i] == SIZE_MAX);
    assert(matrix->v[i] == 0.);
  };

  for (size_t row = 0; row < 3; row++){
    for (size_t col = 0; col < 3; col++){
      float val = 3.*row + col;
      matrix_value_add(matrix, row, col, val);
      for (size_t i = 0; i < 9; i++)
        assert(matrix->v[3*col + row] == val);
    }
  }

  test_copy(matrix);

  /* testing vectors */
  float *v1 = vector_new(3, 0);
  float *res = vector_new(3, 0);
  v1[0] = 1;

  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 0);
  assert(res[1] == 3);
  assert(res[2] == 6);

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 1;
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 1);
  assert(res[1] == 4);
  assert(res[2] == 7);

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 2);
  assert(res[1] == 5);
  assert(res[2] == 8);

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  matrix_Mv(matrix, v1, res, 3);
  assert(res[0] == 3);
  assert(res[1] == 12);
  assert(res[2] == 21);

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 0;
  v1[2] = 0;
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 0);
  assert(res[1] == 1);
  assert(res[2] == 2);

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 1;
  v1[2] = 0;
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 3);
  assert(res[1] == 4);
  assert(res[2] == 5);

  vec_set(res, NULL, 0, 3);
  v1[0] = 0;
  v1[1] = 0;
  v1[2] = 1;
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 6);
  assert(res[1] == 7);
  assert(res[2] == 8);

  vec_set(res, NULL, 0, 3);
  v1[0] = 1;
  v1[1] = 1;
  v1[2] = 1;
  matrix_vM(matrix, v1, res, 3);
  assert(res[0] == 9);
  assert(res[1] == 12);
  assert(res[2] == 15);

  free(res);
  free(v1);
  matrix_free(matrix);

  matrix = matrix_new(9);
  matrix_column_add(matrix, 1, 3, "A");
  matrix_column_add(matrix, 4, 3, "B");
  matrix_column_add(matrix, 7, 3, NULL);
  assert(matrix->n_columns == 9);
  assert(matrix->n_values == 9);
  matrix_column_finalize(matrix);

  for (size_t i = 0; i < 9; i++) {
    assert(matrix->row_index[i] == SIZE_MAX);
    assert(matrix->v[i] == 0);
  };

  float val = 1;
  for (size_t col = 1; col < 9; col +=3){
    for (size_t row = 1; row < 9; row+=3){
      matrix_value_add(matrix, row, col, val);
      assert(matrix->v[(col - 1) + row / 3] == val);
      val *=2;
    }
  }

  /* testing vectors */
  v1 = vector_new(9, 1);
  res = vector_new(9, 0);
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

  vec_set(res, NULL, 0, 9);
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

  matrix_free(matrix);
  free(res);
  free(v1);

  matrix = matrix_new(4);
  matrix_column_add(matrix, 0, 9, "A");
  matrix_column_add(matrix, 1, 9, "B");
  matrix_column_add(matrix, 2, 9, "C");
  matrix_column_add(matrix, 3, 9, "D");
  assert(matrix->n_values == 36);
  matrix_column_finalize(matrix);

  matrix_value_add(matrix, 1, 0, 1);
  matrix_value_add(matrix, 2, 0, 1);
  matrix_value_add(matrix, 2, 0, 1);

  matrix_value_add(matrix, 0, 1, 3);
  matrix_value_add(matrix, 1, 1, 2);
  matrix_value_add(matrix, 2, 1, 2);
  matrix_value_add(matrix, 1, 1, 2);
  matrix_value_add(matrix, 2, 1, 3);

  matrix_value_add(matrix, 0, 2, 3);
  matrix_value_add(matrix, 0, 2, 3);
  matrix_value_add(matrix, 0, 2, 0);

  matrix_value_add(matrix, 1, 2, 3);
  matrix_value_add(matrix, 1, 2, 3);
  matrix_value_add(matrix, 1, 2, 1);

  matrix_value_add(matrix, 2, 2, 8);
  matrix_value_add(matrix, 2, 2, 0);
  matrix_value_add(matrix, 2, 2, 0);

  test_condense(matrix);
}
