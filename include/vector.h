#ifndef VECTOR_H
#define VECTOR_H

#include <stdlib.h>
#include <stdbool.h>

/** @file
 * @brief Definition of vectors and various vector operations
 */

/**
 * @brief A shortcut to vector (array of float)
 */
typedef float* vector_t;

/**
 * @brief Creates new vector of given size and fill with provided values
 * @param size Size of vector to create
 * @param value Value to fill newly created vector
 * @return Pointer to newly created array
 */
float *vector_new(size_t size, float value);

/**
 * @brief Allcocates new vector and copy values from vec into it
 * @param vec Vector to copy
 * @param size Size of vector
 */
float *vector_copy(const float *vec, size_t size);

/**
 * @brief Add oth vector to self considering mask: self += oth
 * @param self Vactor to be modified
 * @param oth Vector to be added
 * @param mask Mask, if NULL, operation is perfomed on all values
 * @param size Size of vector
 */
void vec_add(float *self, const float *oth, const float *mask, size_t size);

/**
 * @brief Substract oth vector from self considering mask: self -= oth
 * @param self Vactor to be modified
 * @param oth Vector to be substracted
 * @param mask Mask, if NULL, operation is perfomed on all values
 * @param size Size of vector
 */
void vec_sub(float *self, const float *oth, const float *mask, size_t size);

/**
 * @brief Scale vector by a scalar
 * @param self Vactor to be modified
 * @param scale Scalar to multiply by
 * @param mask Mask, if NULL, operation is perfomed on all values
 * @param size Size of vector
 */
void vec_scale(float *self, float scale, const float *mask, size_t size);

/**
 * @brief Scalar product of two vectors considering mask
 * @param v1 First vector
 * @param v2 Second vector
 * @param mask Mask, if NULL, operation is perfomed on all values
 * @param size Size of vector
 * @return Scalar product
 */
float vec_scalar(const float *v1, const float *v2, const float *mask, size_t size);


/**
 * @brief Mask vector by other vector, vector is modified in place
 * @param v Vector to mask
 * @param mask Mask, if NULL, no masking is done
 * @param size Size of vector and mask
 */
void vec_mask(float *v, const float *mask, size_t size);

/**
 * @brief Set values of vector to value considering mask
 * @param v Vector to set values
 * @param mask Mask, if NULL, all elements are set
 * @param value Value to set
 * @param size Size of vector and mask
 */
void vec_set(float *v, const float *mask, float value, size_t size);

/**
 * @brief Creates a new mask selecting elements equal to value
 * @param v Vector to mask
 * @param value Value to create mask
 * @param mask Vector where mask will be placed
 * @param size Size of vector and mask
 * @return Number of elements matching criteria
 */
size_t vec_mask_eq(const float *v, float value, float *mask, size_t size);

/**
 * @brief Creates a new mask selecting elements greater or equal to value
 * @param v Vector to mask
 * @param value Value to create mask
 * @param mask Vector where mask will be placed
 * @param size Size of vector and mask
 * @return Number of elements matching criteria
 */
size_t vec_mask_ge(const float *v, float value, float *mask, size_t size);

/**
 * @brief Creates a new mask selecting elements less or equal to value
 * @param v Vector to mask
 * @param value Value to create mask
 * @param mask Vector where mask will be placed
 * @param size Size of vector and mask
 * @return Number of elements matching criteria
 */
size_t vec_mask_le(const float *v, float value, float *mask, size_t size);

/**
 * @brief Creates a new mask selecting elements greater to value
 * @param v Vector to mask
 * @param value Value to create mask
 * @param mask Vector where mask will be placed
 * @param size Size of vector and mask
 * @return Number of elements matching criteria
 */
size_t vec_mask_gt(const float *v, float value, float *mask, size_t size);

/**
 * @brief Creates a new mask selecting elements less to value
 * @param v Vector to mask
 * @param value Value to create mask
 * @param mask Vector where mask will be placed
 * @param size Size of vector and mask
 * @return Number of elements matching criteria
 */
size_t vec_mask_lt(const float *v, float value, float *mask, size_t size);

/**
 * @brief Returns minimum value of vector, considering mask
 * @param v Vector
 * @param mask Mask, if NULL, global minimum returned
 * @param size Size of vector and mask
 */
float vec_min(const float *v, const float *mask, size_t size);

/**
 * @brief Returns maximum value of vector considering mask
 * @param v Vector
 * @param mask Mask, if NULL, global maximum returned
 * @param size Size of vector and mask
 */
float vec_max(const float *v, const float *mask, size_t size);

/**
 * @brief Counts non-zero values in vector considering mask
 * @param v Vector
 * @param mask Mask, if NULL, global count returned
 * @param size Size of vector and mask
 * @return Number of non-0 elements
 */
size_t vec_nnz(const float *v, const float *mask, size_t size);

/**
 * @brief True if there's at least 1 non 0 element, considering mask
 * @param v Vector
 * @param mask Mask, if NULL, global count returned
 * @param size Size of vector and mask
 * @return True if at least one element is non-0
 */
bool vec_any(const float *v, const float *mask, size_t size);

/**
 * @brief Compares two vectors element-wise considering mask
 * @param v1 Vector 1
 * @param v2 Vector 2
 * @param mask Mask, if NULL, global count returned
 * @param size Size of vectors and mask
 * @return true if vectors are same
 */
bool vec_eq(const vector_t v1, const vector_t v2, const vector_t mask,
    size_t size);

/**
 * @brief Indexed element of vector, needed for permutations
 */
typedef struct {
  size_t index; /**< Index of element */
  float value; /**< Value of element */
} elem_indexed_t;

/**
 * @brief Sort vector in ascending order
 * @param vec Vector to sort
 * @param size Size of a vector
 * @return New array of indexed elements, sorted by values in ascending order
 */
elem_indexed_t *vec_sort(const float *vec, size_t size);
#endif /* VECTOR_H */
