#include "algo.h"
#include "vector.h"

float *algo_k_core(matrix_t *graph) {
  const size_t size = graph->n_columns;

  /* Current core index
   * initialized at 0
   */
  float k = 0;

  /* Stores shell indexes of individual nodes
   * initialized at 0 (all nodes are part of 0-core)
   */
  float *k_shell = vector_new(size, 0);

  /* Mask selecting nodes of C
   * initialized at 1: C = V (and G[C] = G)
   */
  float *mask = vector_new(size, 1);

  /* Vector that will contain the deg of nodes of G[C] */
  float deg[size];

  /* While induced sub-graph contains at least one node */
  do {
    /* Reseting degrees */
    vec_set(deg, NULL, 0, size);

    /* Calculating degrees of induced subgraph:
     * by deg = G * mask_{C}:
     *  deg will contain number of edges connecting nodes from C to given node.
     *  For nodes in C it is effectively the degree of G[C].
     */
    matrix_Mv(graph, mask, deg, size);
    float min_deg = vec_min(deg, mask, size);

    /* If all deg larger than k, then they are belonging to higher k-core
     * (at least equal to smallest deg).
     * This ensures that k > smallest degree, and we filter out nodes
     * at each iteraion.
     */
    if (min_deg > k) {
      k = min_deg;  /* Updating k-index */
      /* All selected nodes belongs to updated k-core */
      vec_set(k_shell, mask, k, size);
    }

    /* At each iteration we filter out nodes with deg <= k */
  } while (vec_mask_gt(deg, k, mask, size));

  free(mask);
  return k_shell;
}
