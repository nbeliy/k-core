#ifndef ALGO_H
#define ALGO_H
/** @file
 * @brief Collection of various algorythmes for graphs
 */

#include "matrix.h"

/**
 * @brief Calculates shell index of all nodes in the graph
 * @param graph Graph for k-core decomposition
 * @return Allocated vector of shell indexes for each node of
 * size = number of columns.
 *
 * The graph is assumed to be non-oriented. If graph is oriented
 * the shell index will be calculated based on external degrees.
 */
float *algo_k_core(matrix_t *graph);


#endif
