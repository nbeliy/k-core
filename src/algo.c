#include "algo.h"
#include "vector.h"

float *algo_k_core(matrix_t *graph) {
  size_t size = graph->n_columns;

  /* Current core index
   * initialized at 0
   */
  float k = 0;
  /* Stores k-cores of individual nodes
   * initialized at 0 (all nodes are part of 0-core)
   */
  float *k_deg = vector_new(size, 0);
  /* Mask that determines subgraph
   * initialized at 1 == full graph
   */
  float *mask = vector_new(size, 1);

  /* Vector that will contain the deg of nodes induced sub-graph */
  float *deg = vector_new(size, 0);

  /* While induced subgraph contains at least one node */
  while (vec_any(mask, NULL, size)) {
    /* Calculating degrees of induced subgraph:
     * by deg = G * mask_G\prim:
     *  deg will contain number of edges connecting nodes from G\prim to given node.
     *  For nodes in G\prim it is effectively the degree of induced G\prim.
     */
    matrix_Mv(graph, mask, deg, size);

    /* If no nodes have higher degree than current k, no point to continue */
    /* By definition of k-core, nodes inside it must have deg(v) >= k.
     * If no nodes have more deg than k, then it is the last core,
     * we can stop the search
     */
    if (vec_max(deg, mask, size) <= k) break;

    float min_deg = vec_min(deg, mask, size);

    /* If all deg larger than k,
     * then they are belonging to higher k-core
     * (at least equal to smallest deg)*/
    if (min_deg > k) {
      vec_set(k_deg, mask, min_deg, size);
      k = min_deg;
    }
    /* Re-selecting subgraph */
    vec_mask_gt(deg, k, mask, size);
    /* Resetting degrees */
    vec_set(deg, NULL, 0, size);
  }

  free(mask);
  free(deg);
  return k_deg;
}
