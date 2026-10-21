#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "matrix.h"
#include "vector.h"
#include "algo.h"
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


  float *k_deg = algo_k_core(matrix);
  for (size_t i = 0; i < matrix->n_columns; i++) {
    printf("Node %lu (%s): %.0f\n", i, matrix->col_label[i], k_deg[i]);

  }
  free(k_deg);
  return 0;
}
