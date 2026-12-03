#include <assert.h>
#include <stdio.h>
#include <time.h>

#include "algo.h"
#include "vector.h"
#include "verbose.h"

float *algo_core_slow(matrix_t *graph) {
  clock_t start = clock();
  logger(0, "Starting k-shell decomposition using edges weights\n");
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
  /* Calculating in-degrees of full graph */
  for (size_t i = 0; i < graph->n_values; i++){
    deg[graph->row_index[i]] += graph->v[i];
  }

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
    } else logger(1, "\n");

    /* At each iteration we filter out nodes with deg <= k
     * and recalculating degrees and mask */
    for (size_t i = 0; i < size; i ++) {
      if (mask[i]) {
        k_shell[i] = k;
        if (deg[i] <= k) {
          mask[i] = 0;
          n_nodes--;
          /* Removing edges from this node */
          for (size_t j = graph->col_pointer[i];
               j < graph->col_pointer[i+1]; j++){
            deg[graph->row_index[j]] -= graph->v[j];
          }
        }
      }
    } /* End of mask recalculation */
  }

  free(mask);
  free(deg);
  logger(0, "k-shell decomposition done (took %f seconds)\n",
      (float)(clock() - start) / CLOCKS_PER_SEC);
  return k_shell;
}

float *algo_core_fast(matrix_t *graph) {
  clock_t start_clock = clock();
  logger(0, "Starting k-shell decomposition using Batagelj-Zaverznik alg.\n");

  const size_t size = graph->n_columns;
  size_t d, md = 0;

  /* Array storing degrees of nodes, also will contain shell indexes */
  size_t *deg = (size_t*)calloc(size, sizeof(size_t));
  assert(deg && "No memory aviable!");

  /* Knowing index, will retrieve sorted position */
  size_t *pos = (size_t*)malloc(size * sizeof(size_t));
  assert(pos && "No memory aviable!");

  /* Array storing sorted indexes to nodes */
  size_t *vert = (size_t*)malloc(size * sizeof(size_t));
  assert(vert && "No memory aviable!");

  /* Calculating in-degrees of nodes */
  for (size_t i = 0; i < graph->n_values; i++){
    size_t r = graph->row_index[i];
    d = (deg[r] += 1);
    if (d > md) md = d;
  }

  /* Allocating indexes to bins */
  size_t *bin = (size_t*)calloc((md + 2), sizeof(size_t));
  assert(bin && "No memory aviable!");
  /* Counting number of elements in each bin */
  for (size_t i = 0; i < size; i++)
    bin[deg[i]] += 1;
  bin[md + 1] = 0;
  /* Transforming counts to start positions */
  size_t start = 0;
  for (size_t d = 0; d <= md + 1; d++) {
    size_t count = bin[d];
    bin[d] = start;
    start += count;
  }

  /* Filling vert array with sorted nodes indexes */
  for (size_t v = 0; v < size; v++) {
    pos[v] = bin[deg[v]];
    vert[pos[v]] = v;
    bin[deg[v]] ++;
  }

  /* bin[d] points now to the start of next bin, we reset to the start */
  for (size_t d = md; d > 0; d--) {
    bin[d] = bin[d-1];
  }
  bin[0] = 0;
  /* End of sorting.
   * bin[d] points to start of nodes of deg == d
   * vert[i] contains sorted indexes of nodes
   * pos[v] points where given node is placed in vert
   */

  for (size_t i = 0; i < size; i++) {
    size_t v = vert[i];
    logger(1, "%s deg = %lu\n", graph->col_label[v], deg[v]);
    /* Iterating over neighbors */
    for (size_t j = graph->col_pointer[v];
         j < graph->col_pointer[v + 1];
         j++) {
      size_t u = graph->row_index[j];
      logger(1, " -> %s deg = %lu\n", graph->col_label[u], deg[u]);

      /* Removing 1 form degree of neighbor only if has superiour degree
       * (effectively removing connecting edge)
       */
      if (deg[u] > deg[v]) {
        /* Decreasing degree by one will move element one bin left;
         * Condition deg[u] > deg[v] ensures that u will not be moved before v
         *
         * Moving one bin left consists of exchanging positions with first
         * node (w) of the same bin, then increasing this bin value by one,
         * so it will point to the next node.
         *
         * This will ensure that unprocessed part of nodes is sorted, while
         * preserving order of processed nodes
         */
        size_t du = deg[u];
        size_t pu = pos[u];
        /* Looking for the first node in same bin */
        size_t pw = bin[du];
        size_t w = vert[pw];
        if (u != w) {
          logger(1, "    swapping %s(%lu) and %s(%lu)\n",
                 graph->col_label[u], u,
                 graph->col_label[w], w);
          pos[u] = pw;
          vert[pu] = w;
          pos[w] = pu;
          vert[pw] = u;
        }
        bin[du] ++;
        deg[u] --;
      } /* End of edge removal */
    } /* End of neighbors loop */
  } /* End of vertices loop */

  /* Freeing memory */
  free(pos);
  free(vert);
  free(bin);

  /* Casting deg to float (need better solution) */
  float *res = (float*)malloc(size * sizeof(float));
  for (size_t i = 0; i < size; i++)
    res[i] = deg[i];
  free(deg);

  logger(0, "k-shell decomposition done (took %f seconds)\n",
      (float)(clock() - start_clock) / CLOCKS_PER_SEC);
  return res;
}
