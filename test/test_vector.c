#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "vector.h"

int main() {
  vector_t v1, v2, mask;
  mask = vector_new(5, 1);
  v1 = vector_new(5, 0);
  assert(v1[0] == 0);
  assert(v1[2] == 0);
  assert(v1[4] == 0);
  v1[1] = 1;

  v2 = vector_copy(v1, 5);
  assert(vec_eq(v1, v2, NULL, 5));
  assert(vec_eq(v1, v2, mask, 5));

  v2[2] = 1;
  assert(!vec_eq(v1, v2, mask, 5));
  mask[2] = 0;
  assert(vec_eq(v1, v2, mask, 5));

  vec_add(v1, v2, NULL, 5);
  assert(v1[1] == 2);
  assert(v1[2] == 1);
  vec_sub(v1, v2, mask, 5);
  assert(v1[1] == 1);
  assert(v1[2] == 1);

  vec_scale(v1, 2, NULL, 5);
  assert(v1[0] == 0);
  assert(v1[1] == 2);
  assert(v1[2] == 2);
  vec_scale(v1, 0.5f, mask, 5);
  assert(v1[0] == 0);
  assert(v1[1] == 1);
  assert(v1[2] == 2);

  assert(vec_scalar(v1, v2, NULL, 5) == 3);
  assert(vec_scalar(v1, v2, mask, 5) == 1);

  vec_mask(v2, mask, 5);
  assert(v2[0] == 0);
  assert(v2[1] == 1);
  assert(v2[2] == 0);

  vec_set(mask, NULL, 0, 5);
  assert(mask[0] == 0);
  assert(mask[1] == 0);
  assert(mask[2] == 0);


  free(v1);
  free(v2);
  free(mask);
}
