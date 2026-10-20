#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "matrix.h"
#include "vector.h"
#include "graphml.h"


int main(int argc, char *argv[]) {
  matrix_t* matrix;

  graphml_init(25 * 8, 20);

  assert(argc >= 2);
  if (argc >=3)
    matrix = load_graph(argv[1], argv[2]);
  else
    matrix = load_graph(argv[1], NULL);

  if (matrix == NULL) {
    fprintf(stderr, "Failed to load graph!\n");
    exit(10);
  }

  // Getting degrees of full graph
  size_t size = matrix->n_columns;

  float k = 0; /* Current shell index */
  float *k_deg = vector_new(size, 0); /* Shell indexes of individual nodes */
  float *mask = vector_new(size, 1); /* Current selection of subgraph */

  float *deg = vector_new(size, 0); /* Will contain external degrees of subgraph */
  while (any(mask, NULL, size)) { /* While subgraph contains at least one node */
    vec_set(deg, NULL, 0, size);
    /* Calculating degrees of induced subgraph */
    matrix_Mv(matrix, mask, deg, size);

    /* If no nodes have higher degree than current k, no point to continue */
    if (vec_max(deg, mask, size) <= k) break;

    float min_deg = vec_min(deg, mask, size); /* Minimum deg- */

    /* If all deg larger than k, they belong to corresponding core */
    if (min_deg > k) {
      vec_set(k_deg, mask, min_deg, size);
      /* Next k to test is the min deg */
      k = min_deg;
    }
    /* Re-selecting subgraph */
    free(mask);
    mask = vec_mask_gt(deg, k, size);
  }

  for (size_t i = 0; i < size; i++) {
    printf("Node %lu (%s): %f\n", i, matrix->col_label[i], k_deg[i]);

  }
  free(k_deg);
  free(mask);
  free(deg);

  return 0;
}
