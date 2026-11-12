#include <string.h>

#if __STDC_VERSION__ > 201710L
  /* INFINITY moved to float sice C23 */
  #include <float.h>
#else
  #include <math.h>
#endif

#include "vector.h"

#ifdef TEST_MASK
  #undef TEST_MASK
#endif
#define TEST_MASK(m, i) (m == NULL || m[i])

float *vector_new(size_t size, float value) {
  float *res = (float*)malloc(size * sizeof(float));
  for (size_t i = 0; i < size; i++)
    res[i] = value;
  return res;
}

float *vector_copy(const float *vec, size_t size) {
  float *res = (float*)malloc(size * sizeof(float));
  memcpy(res, vec, size * sizeof(float));
  return res;
}

void vec_add(float *self, const float *oth, const float *mask, size_t size) {
  for (size_t i = 0; i < size; i++) {
    if TEST_MASK(mask, i)
      self[i] += oth[i];
  }
}

void vec_sub(float *self, const float *oth, const float *mask, size_t size){
  for (size_t i = 0; i < size; i++) {
    if TEST_MASK(mask, i)
      self[i] -= oth[i];
  }
}

void vec_scale(float *self, float scale, const float *mask, size_t size){
  for (size_t i = 0; i < size; i++) {
    if TEST_MASK(mask, i)
      self[i] *= scale;
  }
}

float vec_scalar(const float *v1, const float *v2, const float *mask, size_t size){
  float res = 0;
  for (size_t i = 0; i < size; i++) {
    if TEST_MASK(mask, i)
      res += v1[i] * v2[i];
  }
  return res;
}

void vec_mask(float *v, const float *mask, size_t size){
  if (mask == NULL) return;
  for (size_t i = 0; i < size; i++) {
    if (mask[i] == 0)
      v[i] = 0;
  }
}

void vec_set(float *v, const float *mask, float value, size_t size){
  for (size_t i = 0; i < size; i++) {
    if TEST_MASK(mask, i)
      v[i] = value;
  }
}

size_t vec_mask_eq(const float *v, float value, float *mask, size_t size){
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (v[i] == value){
      mask[i] = 1;
      count ++;
    }
    else
      mask[i] = 0;
  }
  return count;
}

size_t vec_mask_ge(const float *v, float value, float *mask, size_t size){
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (v[i] >= value){
      mask[i] = 1;
      count ++;
    }
    else
      mask[i] = 0;
  }
  return count;
}

size_t vec_mask_le(const float *v, float value, float *mask, size_t size){
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (v[i] <= value)
      mask[i] = 1;
    else
      mask[i] = 0;
  }
  return count;
}

size_t vec_mask_gt(const float *v, float value, float *mask, size_t size){
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (v[i] > value) {
      mask[i] = 1;
      count ++;
    }
    else
      mask[i] = 0;
  }
  return count;
}

size_t vec_mask_lt(const float *v, float value, float *mask, size_t size){
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (v[i] < value) {
      mask[i] = 1;
      count ++;
    }
    else
      mask[i] = 0;
  }
  return count;
}

float vec_min(const float *v, const float *mask, size_t size){
  float res = INFINITY;
  for (size_t i = 0; i < size; i++) {
    if (TEST_MASK(mask, i) && (v[i] < res))
      res = v[i];
  }
  return res;
}

float vec_max(const float *v, const float *mask, size_t size){
  float res = -INFINITY;
  for (size_t i = 0; i < size; i++) {
    if (TEST_MASK(mask, i) && (v[i] > res))
      res = v[i];
  }
  return res;
}

size_t vec_nnz(const float *v, const float *mask, size_t size){
  size_t res = 0;
  for (size_t i = 0; i < size; i++) {
    if (TEST_MASK(mask, i) && v[i])
      res += 1;
  }
  return res;
}

bool vec_any(const float *v, const float *mask, size_t size){
  for (size_t i = 0; i < size; i++) {
    if (TEST_MASK(mask, i) && (v[i] != 0))
      return true;
  }
  return false;
}

bool vec_eq(const vector_t v1, const vector_t v2, const vector_t mask,
    size_t size){
  for (size_t i = 0; i < size; i++) {
    if (TEST_MASK(mask, i) && (v1[i] != v2[i]))
      return false;
  }
  return true;
}

int elem_cmp(const void* a, const void* b) {
  elem_indexed_t arg1 = *(const elem_indexed_t*)a;
  elem_indexed_t arg2 = *(const elem_indexed_t*)b;

  if (arg1.value < arg2.value) return -1;
  if (arg1.value > arg2.value) return 1;
  return 0;
}

elem_indexed_t *vec_sort(const float *vec, size_t size) {
  elem_indexed_t *sorted = (elem_indexed_t*)malloc(
      size * sizeof(elem_indexed_t));
  for (size_t i = 0; i < size; i++){
    sorted[i].index = i;
    sorted[i].value = vec[i];
  }
  qsort(sorted, size, sizeof(elem_indexed_t), elem_cmp);
  return sorted;
}
