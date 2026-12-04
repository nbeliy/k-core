#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "matrix.h"
#include "vector.h"
#include "algo.h"
#include "graphml.h"

int main() {
  matrix_t* matrix;
  graphml_init(25 * 8, 20);
  float *k_deg;
  float ref[25] = {0, 0, 0, 2, /* n0, n1, n2, n3 */
                   1, 1, 1, 1, /* n4, n5, n6, n7 */
                   1, 2, 2, 2, /* n8, n9, n10, n11 */
                   2, 3, 3, 3, /* n12, n13, n14, n15 */
                   3, 3, 3, 3, /* n16, n17, n18, n19 */
                   3, 3, 3, 4, /* n20, n21, n22, n23 */
                   3           /* n24 */
                   };

  assert((matrix = load_graph("test/test.graphml", "G0", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);
  matrix_free(matrix);

  /* no loops */
  ref[3] = 0;
  ref[23] = 3;
  assert((matrix = load_graph("test/test.graphml", "G1", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);
  matrix_free(matrix);

  /* Simple graph */
  ref[9] = 1;
  ref[10] = 1;
  assert((matrix = load_graph("test/test.graphml", "G2", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 25));
  free(k_deg);
  matrix_free(matrix);

  /* Directed graph */
  ref[0] = 0;
  ref[1] = 1;
  ref[2] = 1;
  ref[3] = 1;
  ref[4] = 1;
  assert((matrix = load_graph("test/test.graphml", "GD", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);
  matrix_free(matrix);

  /* Directed graph with inverted direction */
  ref[0] = 1;
  ref[1] = 1;
  ref[2] = 1;
  ref[3] = 1;
  ref[4] = 0;
  assert((matrix = load_graph("test/test.graphml", "GDI", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);
  matrix_free(matrix);

  /* Directed graph with inverted direction */
  ref[0] = 0;
  ref[1] = 0;
  ref[2] = 0;
  ref[3] = 0;
  ref[4] = 0;
  assert((matrix = load_graph("test/test.graphml", "GT", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);
  matrix_free(matrix);

  /* Isolated nodes */
  ref[0] = 0;
  ref[1] = 0;
  ref[2] = 0;
  ref[3] = 0;
  ref[4] = 0;
  assert((matrix = load_graph("test/test.graphml", "GI", NULL)));
  k_deg = algo_core_fast(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);

  k_deg = algo_core_slow(matrix);
  assert(vec_eq(ref, k_deg, NULL, 5));
  free(k_deg);
  matrix_free(matrix);
  return 0;
}
