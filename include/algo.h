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
 * Algorythm uses sum edges weights for degres calculation, and
 * thus can be used for generalized cores.
 */
float *algo_k_core(matrix_t *graph);

/**
 * @brief Calculates shell index of all nodes in the graph
 * @param graph Graph for k-core decomposition
 * @return Allocated vector of shell indexes for each node of
 * size = number of columns.
 *
 * The graph is assumed to be non-oriented. If graph is oriented
 * the shell index will be calculated based on external degrees.
 *
 * Function implements the algorythm by V. Batagelj and  M. Zaversnik
 * [arxiv:cs/0310049v1], that is slightly faster than direct approach
 * of algo_k_core. However it ignores edge weights, and can be used
 * only for classic k-core calculation, not the extended one.
 */
float *algo_batagelj(matrix_t *graph);

#endif
