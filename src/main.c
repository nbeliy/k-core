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

  printf("Decomposition into k-cores\n");
  float *k_deg = algo_k_core(matrix);
  elem_indexed_t * k_sorted = vec_sort(k_deg, matrix->n_columns);
  free(k_deg);
  int core = -1;
  for (size_t i = 0; i < matrix->n_columns; i++) {
    size_t index = k_sorted[i].index;
    int value = k_sorted[i].value;
    if (value != core) {
      core = value;
      printf("\nCore %d:\n\t", core);
    }
    printf("'%s', ", matrix->col_label[index]);

  }
  printf("\n");
  free(k_sorted);
  return 0;
}
