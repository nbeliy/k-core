/*
 * Parces graphml file and create sparce matrix structure
*/
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "graphml.h"
#include "/opt/local/include/libmxml4/mxml.h"
#include "hashmap.h"
#include "css_matrix.h"

/* Structure representing node in hashmap */
typedef struct {
    const char *label;  /* Label of the node */
    size_t index; /* Index of the node in order of apperance */
} Node;

/* Fuctions for creating hashmap */
int node_compare(const void *a, const void *b, void *udata) {
    const Node *ua = a;
    const Node *ub = b;
    return strcmp(ua->label, ub->label);
}

uint64_t node_hash(const void *item, uint64_t seed0, uint64_t seed1) {
    const Node *node = item;
    return hashmap_sip(node->label, strlen(node->label), seed0, seed1);
}

/* Load Graph from provided file, allocates sparce matrix
 * Parameters:
 *  const *char fname: filename of graphml file to load
 *  const *char gname: name of the graph to load, if empty,
 *                     first found graph will be loaded
 */
csc_matrix_t *load_graph(const char *fname, const char *gname) {
  mxml_node_t *root, *graph;
  mxml_index_t *i_node, *i_edge;
  csc_matrix_t *matrix;
  size_t v_count;
  bool graph_oriented;

  struct hashmap *map = hashmap_new(
      sizeof(Node), 0, 0, 0,
      node_hash, node_compare, NULL, NULL);

  root = mxmlLoadFilename(/*top*/NULL, NULL, fname);
  if ((gname == NULL) || (strlen(gname) == 0)) {
    printf("Searching for first Graph...\n");
    graph = mxmlFindElement(root, root, "graph",
                            NULL, NULL, MXML_DESCEND_ALL);
  }
  else {
    printf("Searching for Graph '%s'...\n", gname);
    graph = mxmlFindElement(root, root, "graph",
                            "id", gname, MXML_DESCEND_ALL);
  }
  assert(graph != NULL && "No graph found!");

  /* checking if graph is oriented or not */
  const char * edgedefault = mxmlElementGetAttr(graph, "edgedefault");
  if (strcmp(edgedefault, "undirected") == 0) {
    graph_oriented = false;
    printf("Graph is undirected by default\n");
  } else if (strcmp(edgedefault, "directed") == 0) {
    graph_oriented = true;
    printf("Graph is directed by default\n");
  } else {
    assert(false && "edgedefault must be either directed or undirected");
  }

  /* building indexes to nodes and edges */
  i_node = mxmlIndexNew(graph, "node", "id");

  /* Pass 1, filling hashmap */
  v_count = 0;
  mxml_node_t * node = mxmlIndexReset(i_node);
  while ((node = mxmlIndexEnum(i_node)) != NULL){
    printf("New node %s at %p\n", mxmlElementGetAttr(node, "id"), node);
    mxml_node_t *child = mxmlGetLastChild(node);
    /* ignoring nodes containing soub-graphs */
    if (child) {
      printf("Subnode %p: %s\n", child, mxmlGetElement(child));
      continue;
    }
    Node vertex = {mxmlElementGetAttr(node, "id"), v_count++};
    hashmap_set(map, &vertex);
  }
  mxmlIndexDelete(i_node); // index of nodes not needed
  /* Checking unicness of labels */
  assert((v_count == hashmap_count(map)) &&
      "Vertices counts mismuch, duplicated entires?");
  matrix = csc_matrix_new(v_count);

  /* Pass 2: counting edges */
  i_edge = mxmlIndexNew(graph, "edge", NULL);
  node = mxmlIndexReset(i_edge);
  mxmlIndexEnum(i_edge);
  while (node != NULL){
    const char *id = mxmlElementGetAttr(node, "id");
    const char *source = mxmlElementGetAttr(node, "source");
    const char *target = mxmlElementGetAttr(node, "target");
    const char *directed = mxmlElementGetAttr(node, "directed");
    printf("New edge %s: %s -> %s (%p)\n", id, source, target, node);

    Node n_source = {source, 0};
    Node n_target = {target, 0};
    const Node *v_source = hashmap_get(map, &n_source);
    const Node *v_target = hashmap_get(map, &n_target);
    if (v_source == NULL) {
      fprintf(stderr, "Edge %s (%s->%s): source node not found",
          id, source, target);
      assert(false);
    }
    if (v_target == NULL) {
      fprintf(stderr, "Edge %s (%s->%s): target node not found",
          id, source, target);
      assert(false);
    }
    bool oriented = graph_oriented;
    if (directed) {
      if (strcmp(directed, "true") == 0) {
        oriented = true;
      } else if (strcmp(directed, "false") == 0) {
        oriented = false;
      } else {
        fprintf(stderr, "Edge %s (%s->%s): oriented must "
            "be either true or false!", id, source, target);
        assert(false);
      }
    }
    csc_matrix_add_column(matrix, v_source->index, 1,
        v_source->label);
    if (!oriented) {
      csc_matrix_add_column(matrix, v_target->index, 1,
          v_target->label);
    }
    node = mxmlIndexEnum(i_node);
  }
  csc_matrix_column_finalize(matrix);

  /* Pass 3: Adding edges */
  node = mxmlIndexReset(i_edge);
  mxmlIndexEnum(i_edge);
  while (node != NULL){
    const char *id = mxmlElementGetAttr(node, "id");
    const char *source = mxmlElementGetAttr(node, "source");
    const char *target = mxmlElementGetAttr(node, "target");
    const char *directed = mxmlElementGetAttr(node, "directed");
    printf("New edge %s: %s -> %s (%p)\n", id, source, target, node);

    bool oriented = graph_oriented;
    if (directed) {
      if (strcmp(directed, "true") == 0) {
        oriented = true;
      } else if (strcmp(directed, "false") == 0) {
        oriented = false;
      } else {
        fprintf(stderr, "Edge %s (%s->%s): oriented must "
            "be either true or false!", id, source, target);
        assert(false);
      }
    }

    Node n_source = {source, 0};
    Node n_target = {target, 0};
    const Node *v_source = hashmap_get(map, &n_source);
    const Node *v_target = hashmap_get(map, &n_target);
    size_t row = v_target->index;
    size_t col = v_source->index;

    csc_matrix_add_value(matrix, row, col, 1, id);
    if (!oriented) {
      csc_matrix_add_value(matrix, col, row, 1, id);
    }
    node = mxmlIndexEnum(i_node);
  }
  // free stuff
  hashmap_free(map);
  mxmlIndexDelete(i_edge);
  mxmlDelete(graph);
  mxmlDelete(root);

  return matrix;
}
