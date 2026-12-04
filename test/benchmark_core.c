#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <time.h>

#include "matrix.h"
#include "graphml.h"
#include "verbose.h"
#include "algo.h"

int main(int argc, char** argv) {
  assert(argc == 3);
  char *path = argv[1];
  int iter = atoi(argv[2]);
  clock_t start;
  matrix_t* matrix;
  size_t nodes, edges;

  setVerbose(-1);
  graphml_init(25 * 8, 20);

  assert((matrix = load_graph(path, NULL, NULL)));
  nodes = matrix->n_columns;
  edges = matrix->n_values;

  printf("Measuring k-core graph from %s with %lu nodes and %lu edges\n",
      path, nodes, edges);

  printf("Fast algorythm\n");
  start = clock();
  for (int i = 0; i < iter; i ++) {
    free(algo_core_fast(matrix));
  }
  float total_time = (float)(clock() - start) / CLOCKS_PER_SEC;
  printf("%d iterations took %g seconds in total\n", iter, total_time);
  total_time /= iter;
  printf("\t %g seconds per iteration\n", total_time);
  printf("\t %g seconds per iteration and node\n", total_time / nodes);
  printf("\t %g seconds per iteration and edge\n", total_time / edges);

  printf("Slow algorythm\n");
  start = clock();
  for (int i = 0; i < iter; i ++) {
    free(algo_core_slow(matrix));
  }
  total_time = (float)(clock() - start) / CLOCKS_PER_SEC;
  printf("%d iterations took %g seconds in total\n", iter, total_time);
  total_time /= iter;
  printf("\t %g seconds per iteration\n", total_time);
  printf("\t %g seconds per iteration and node\n", total_time / nodes);
  printf("\t %g seconds per iteration and edge\n", total_time / edges);

  matrix_free(matrix);
}
