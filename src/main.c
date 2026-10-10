#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "css_matrix.h"
#include "graphml.h"


int main(int argc, char *argv[]) {
  csc_matrix_t* matrix;
  assert(argc >= 2);
  if (argc >=3)
    matrix = load_graph(argv[1], argv[2]);
  else
    matrix = load_graph(argv[1], NULL);

  return 0;
}
