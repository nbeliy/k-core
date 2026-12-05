#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "matrix.h"
#include "graphml.h"
#include "verbose.h"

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
  matrix_free(matrix);

  printf("Measuring loading graph from %s with %lu nodes and %lu edges\n",
      path, nodes, edges);

  float time = 0;
  float time2 = 0;
  for (int i = 0; i < iter; i ++) {
    start = clock();
    assert((matrix = load_graph(path, NULL, NULL)));
    float x = (float)(clock() - start) / CLOCKS_PER_SEC;
    time += x;
    time2 += x*x;
    matrix_free(matrix);
  }
  printf("%d iterations took %g seconds in total\n", iter, time);
  time /= iter;
  float var = sqrtf(time2 / iter - time * time);
  printf("\t %e +- %e seconds per iteration\n", time, var);
}
