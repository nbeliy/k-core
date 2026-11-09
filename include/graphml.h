#ifndef GRAPHHML_H
#define GRAPHHML_H

#include "matrix.h"

/** @file
 * @brief Loadind and saving graph from/to graphml file.
 */

/**
 * @brief Initialization of buffer.
 * @param strlen Expected maximum length of element names, attributes names and values.
 * @param levels Expected maximum depth of file.
 *
 * In case of buffer overflow is encountered, increase levels, if long nodes names are expected, increase strlen
 */
void graphml_init(unsigned long strlen /**< Expected lenght of elements in bytes */,
    unsigned long levels);

/**
 * @brief Loads graphml file and generate corresponding matrix.
 * @param fname Path to file to load (must exist).
 * @param gname Graph name to load, in NULL, then first found graph is loaded.
 * @param attr Name of attribute to interpret as edge weights, if NULL, all weights will be set to 1. String weights are not supported, other types will be converted to float.
 *
 * Supports nested, oriented and non oriented simple and multi-graphs.
 * Will load nodes names and egdes sources and targets;
 * edges id are ignored, any attributed associated to nodes are also ignored.
 * If input graph is multigraph, matrix will contain duplicated entries, wich
 * will not render mathematical operations on matrix invalid.
 * Run matrix_condense() to make each element unique.
 */
matrix_t *load_graph(const char *fname, const char *gname, const char *attr);

#endif //GRAPHHML_H

