#ifndef GRAPHHML_H
#define GRAPHHML_H

#include <stdio.h>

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
void graphml_init(unsigned long strlen, unsigned long levels);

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

/**
 * @brief Open file for saving graph
 * @param path Path to file to save into
 * @return Pointer to file
 *
 * Opened file is replaced, and a preambula is written to it
 */
FILE *save_init(const char* path);

/**
 * @brief Closes opened file
 * @param fp Pointer to opened file
 */
void save_close(FILE *fp);

/**
 * @brief Writes key definition to opened file
 * @param fp Pointer to opened file
 * @param id Key id
 * @param type Type of the key: graph, edge, node
 * @param name Name of the key
 *
 * The type of data is float, without default value
 */
void save_key(FILE *fp, const char *id, const char *type, const char* name);

/**
 * @brief Writes graph to file
 * @param fp Opened file
 * @param graph Pointer to the graph to write
 * @param name Name of the graph
 * @param edge_key Key id of the edge data, if NULL no edge data is saved
 * @param node_key Key id of the node data, if NULL no edge data is saved
 * @param node_data Float array with node weights,
 * assumed of size as number of nodes
 *
 * Can be called several times to save different graphs. Uniqness of names
 * is not verified.
 */
void save_graph(FILE *fp, matrix_t *graph, const char *name,
                const char *edge_key,
                const char *node_key, const float *node_data);

#endif //GRAPHHML_H

