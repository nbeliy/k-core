#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <time.h>
#include <math.h>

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
  float time = 0;
  float time2 = 0;
  for (int i = 0; i < iter; i ++) {
    start = clock();
    free(algo_core_fast(matrix));
    float x = (float)(clock() - start) / CLOCKS_PER_SEC;
    time += x;
    time2 += x*x;
  }
  printf("%d iterations took %g seconds in total\n", iter, time);
  time /= iter;
  float var = sqrtf(time2 / iter - time * time);
  printf("\t %e +- %e seconds per iteration\n", time, var);

  printf("Slow algorythm\n");
  time = 0;
  time2 = 0;
  for (int i = 0; i < iter; i ++) {
    start = clock();
    free(algo_core_slow(matrix));
    float x = (float)(clock() - start) / CLOCKS_PER_SEC;
    time += x;
    time2 += x*x;
  }
  printf("%d iterations took %g seconds in total\n", iter, time);
  time /= iter;
  var = sqrtf(time2 / iter - time * time);
  printf("\t %e +- %e seconds per iteration\n", time, var);

  matrix_free(matrix);
}
