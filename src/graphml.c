/*
 * Parces graphml file and create sparce matrix structure
*/
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "/opt/local/include/libmxml4/mxml.h"
#include "hashmap.h"

#define MAXSTR 20

/* Structure representing node in hashmap */
typedef struct Node {
    const char *label;  /* Label of the node */
    size_t index; /* Index of the node in order of apperance */
    size_t count; /* Count of outgoing eges from the node */
} Node;

Node *init_node(const char *id, int index) {
  Node *vertex = (Node*)malloc(sizeof(Node));
  const int n_chars = strlen(id) + 1;
  char *label = (char*)malloc(sizeof(char) * n_chars);
  strcpy(label, id);
  printf("Adding %s\n", label);
  vertex->label = label;
  vertex->index = index;
  vertex->count = 0;

  return vertex;
}

/* Fuctions for creating hashmap */
int node_compare(const void *a, const void *b, void *udata) {
    const Node *ua = a;
    const Node *ub = b;
    return strncmp(ua->label, ub->label, MAXSTR);
}

uint64_t node_hash(const void *item, uint64_t seed0, uint64_t seed1) {
    const Node *node = item;
    return hashmap_sip(node->label, strlen(node->label), seed0, seed1);
}


/* Load graphml file
 *
 * Parameters:
 *  mxml_node_t *root: will contain pointer to the root of xml
 *  mxml_index_t *i_node: will contain pointer to nodes index
 *  mxml_index_t *i_edge: will contain pointer to edges index
 *  const *char fname: filename of graphml file to load
 *  const *char gname: name of the graph to load, if empty,
 *                     first found graph will be loaded
 */
void load_file(mxml_node_t *root,
               mxml_index_t *i_node, mxml_index_t *i_edge,
               const char *fname, const char *gname) {
}

/* Load Graph from provided file, allocates sparce matrix
 * Parameters:
 *  const *char fname: filename of graphml file to load
 *  const *char gname: name of the graph to load, if empty,
 *                     first found graph will be loaded
 */
void load_graph(const char *fname, const char *gname) {
  mxml_node_t *root, *graph;
  mxml_index_t *i_node, *i_edge;
  int v_count = 0, e_count = 0;
  bool graph_oriented = true;

  struct hashmap *map = hashmap_new(
      sizeof(Node), 0, 0, 0,
      node_hash, node_compare, NULL, NULL);

  root = mxmlLoadFilename(/*top*/NULL, NULL, fname);
  if ((gname == NULL) || (strlen(gname) == 0)) {
    printf("Searching for Graph '%s'...\n", gname);
    graph = mxmlFindElement(root, root, "graph",
                            "id", gname, MXML_DESCEND_FIRST);
  }
  else {
    printf("Searching for first Graph...");
  graph = mxmlFindElement(root, root, "graph",
                            NULL, NULL, MXML_DESCEND_FIRST);
  }
  assert(graph != NULL && "No graph found!");

  /* checking if graph is oriented or not */
  const char * edgedefault = mxmlElementGetAttr(graph, "edgedefault");
  if (strcmp(edgedefault, "undirected") == 0) {
    graph_oriented = false;
    printf("Graph is undirected by default");
  } else if (strcmp(edgedefault, "directed") == 0) {
    graph_oriented = true;
    printf("Graph is directed by default");
  } else {
    assert(false && "edgedefault must be either directed or undirected");
  }

  /* building indexes to nodes and edges */
  i_node = mxmlIndexNew(graph, "node", "id");

  /* Pass 1, filling hashmap */
  v_count = 0;
  for (mxml_node_t *node = mxmlIndexReset(i_node);
       node != NULL;
       node = mxmlIndexEnum(i_node)) {
    Node *vertex = init_node(mxmlElementGetAttr(node, "id"), v_count++);
    hashmap_set(map, vertex);
    /* Hashmap copy object, so no need to keep it there */
    free(vertex);
  }
  mxmlIndexDelete(i_node); // index of nodes not needed
  /* Checking unicness of labels */
  assert((v_count == hashmap_count(map)) &&
      "Vertices counts mismuch, duplicated entires?");

  /* Pass 2: counting edges */
  i_edge = mxmlIndexNew(graph, "edge", "id");
  e_count = 0;
  for (mxml_node_t *node = mxmlIndexReset(i_edge);
       node != NULL;
       node = mxmlIndexEnum(i_edge)) {
    const char *id = mxmlElementGetAttr(node, "id");
    const char *source = mxmlElementGetAttr(node, "source");
    const char *target = mxmlElementGetAttr(node, "target");
    const char *directed = mxmlElementGetAttr(node, "directed");

    Node *v_source = hashmap_get(map, source);
    Node *v_target = hashmap_get(map, target);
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
    if (oriented) {
      e_count += 1;
      v_source->count += 1;
    } else {
      e_count += 2;
      v_source->count += 1;
      v_target->count += 1;
    }
  }

  /* Allocating memory for sparce matrix and filling column indexes */

}
