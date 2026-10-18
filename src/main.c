#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "css_matrix.h"
#include "graphml.h"


int main(int argc, char *argv[]) {
  csc_matrix_t* matrix;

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
  while (any(mask, NULL, size)) { /* While subgraph contains at least one node */
    /* Outbound half-degrees of current sub-graph */
    float *deg = Mv(matrix, mask, size); /* The deg- ofnodes in sub-graph */
    float min_deg = min(deg, mask, size); /* Minimum deg- */
    float max_deg = max(deg, mask, size); /* Maximum deg- */

    /* If no nodes have higher degree than current k, no point to continue */
    if (max_deg <= k) break;

    /* If minimum deg below k, they belongs to corresponding core */
    if (min_deg <= k) {
      free(mask);
      /* Selecting nodes with deg > k */
      mask = mask_gt(deg, k, size);
      free(deg);
      continue;
    }

    /* All deg(v) > k, adding them to corresponding k-core */
    set(k_deg, mask, min_deg, size);
    free(mask);
    /* Next k to test is the min deg */
    k = min_deg;
    /* Excluding nodes with deg(v) == min_deg */
    mask = mask_gt(deg, k, size);
    free(deg);
  }

  for (size_t i = 0; i < size; i++) {
    printf("Node %lu (%s): %f\n", i, matrix->col_label[i], k_deg[i]);

  }
  return 0;
}
