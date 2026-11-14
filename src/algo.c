#include <assert.h>

#include "algo.h"
#include "vector.h"
#include "verbose.h"

float *algo_k_core(matrix_t *graph) {
  logger(0, "Starting k-shell decomposition\n");
  const size_t size = graph->n_columns;

  /* Current core index
   * initialized at 0
   */
  float k = 0;

  /* Stores shell indexes of individual nodes
   * initialized at 0 (all nodes are part of 0-core)
   */
  float *k_shell = vector_new(size, 0);
  assert(k_shell && "No memory aviable!");

  /* Mask selecting nodes of C
   * initialized at 1: C = V (and G[C] = G)
   */
  float *mask = vector_new(size, 1);
  assert(mask && "No memory aviable!");

  /* Vector that will contain the deg of nodes of G[C] */
  float *deg = vector_new(size, 0);
  assert(deg && "No memory aviable!");
  /* Calculating degrees of full graph */
  matrix_Mv(graph, mask, deg, size);

  /* Number of remaining nodes nodes in graph */
  size_t n_nodes = size;

  while (n_nodes > 0) {
    /* Reseting degrees */
    logger(1, "Testing k = %.0f (%lu nodes)\n", k, n_nodes);

    /* Calculating degrees of induced subgraph:
     * by deg = G * mask_{C}:
     *  deg will contain number of edges connecting nodes from C to given node.
     *  For nodes in C it is effectively the degree of G[C].
     */
    float min_deg = vec_min(deg, mask, size);
    logger(1, "\tMinimum degree: %.0f", min_deg);

    /* If all deg larger than k, then they are belonging to higher k-core
     * (at least equal to smallest deg).
     * This ensures that k > smallest degree, and we filter out nodes
     * at each iteraion.
     */
    if (min_deg > k) {
      logger(1, " -> Updating k\n");
      k = min_deg;  /* Updating k-index */
      /* All selected nodes belongs to updated k-core */
      vec_set(k_shell, mask, k, size);
    } else logger(1, "\n");

    /* At each iteration we filter out nodes with deg <= k
     * and recalculating degrees and mask */
    for (size_t i = 0; i < size; i ++) {
      if (mask[i] && deg[i] <= k) {
        mask[i] = 0;
        n_nodes--;
        /* Removing edges from this node */
        for (size_t j = graph->col_pointer[i];
             j < graph->col_pointer[i+1]; j++){
          deg[graph->row_index[j]] -= graph->v[j];
        }
      }
    } /* End of mask recalculation */
  }

  free(mask);
  free(deg);
  logger(0, "k-shell decomposition done\n");
  return k_shell;
}
