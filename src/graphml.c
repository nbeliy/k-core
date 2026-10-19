/** @file
 * @brief Parces graphml file and create sparce matrix structure
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "xml.h"
#include "graphml.h"
#include "hashmap.h"
#include "css_matrix.h"

#define MAXATTR 4

static unsigned long STRLEN = 0;
static unsigned long long BUFSIZE = 0;


/* Structure representing node in hashmap */
typedef struct {
    const char *label;  /* Label of the node */
    size_t index; /* Index of the node in order of apperance */
} Node;

/* Fuctions for creating hashmap */
#pragma GCC diagnostic push /* Need too keep udata for hashmap implementation */
#pragma GCC diagnostic ignored "-Wunused-parameter"
int node_compare(const void *a, const void *b, void *udata) {
    const Node *ua = a;
    const Node *ub = b;
    return strcmp(ua->label, ub->label);
}
#pragma GCC diagnostic pop

uint64_t node_hash(const void *item, uint64_t seed0, uint64_t seed1) {
    const Node *node = item;
    return hashmap_sip(node->label, strlen(node->label), seed0, seed1);
}

void free_attributes(char **values, size_t size) {
  for (size_t i = 0; i < size; i++) {
    free(values[i]);
    values[i] = NULL;
  }
}

void free_all(FILE *fp, yxml_t *x, struct hashmap *map,
    csc_matrix_t *matrix, char **attributes, char **values, size_t size) {
  if (x != NULL) {
    xml_close(fp, x, false);
    free(x);
  }
  if (fp != NULL)
    fclose(fp);
  hashmap_free(map);
  csc_matrix_free(matrix);
  free_attributes(values, size);
  free_attributes(attributes, size);
}

void graphml_init(unsigned long strlen, unsigned long levels) {
  if (BUFSIZE != 0) {
    fprintf(stderr, "graphml already initialized!\n");
    exit(10);
  }
  STRLEN = strlen;
  BUFSIZE = levels * STRLEN;

}

csc_matrix_t *load_graph(const char *fname, const char *gname) {
  if (BUFSIZE == 0) {
    fprintf(stderr, "graphml hasn't been initialised!\n");
    exit(10);
  }
  FILE *fp;
  /* yxml variables */
  yxml_t *x = malloc(sizeof(yxml_t) + BUFSIZE);
  yxml_ret_t r;

  /* xml-parsing variables */
  xml_position_t graph, node, edge;
  bool graph_oriented;
  char *attributes[MAXATTR] = {NULL}; /* Will hold attributes names */
  char *values[MAXATTR] = {NULL}; /* Will hold attributes values */
  char buffer[STRLEN];
  long lvl; /* Level counter for XML navigation */

  /* Matrix releted variables */
  csc_matrix_t *matrix = NULL;
  size_t v_count;
  struct hashmap *map = hashmap_new(
      sizeof(Node), 0, 0, 0,
      node_hash, node_compare, NULL, NULL);

  for (size_t i = 0; i < MAXATTR; i++) {
    attributes[i] = (char*)calloc(STRLEN, sizeof(char));
  }

  fp = fopen(fname, "rb");
  if (fp == NULL) {
    fprintf(stderr, "Can't open file at %s\n", fname);
    goto error;
  }
  yxml_init(x, x+1, BUFSIZE);

  if ((gname == NULL) || (strlen(gname) == 0)) {
    printf("Searching for first Graph in %s...\n", fname);
  }
  else {
    printf("Searching for Graph '%s' in %s...\n", gname, fname);
  }

  graph = xml_find_element(fp, x, "graphml", NULL, NULL, 0, 0);
  if (graph.pos >= 0) {
    xml_report_pos(graph, buffer, STRLEN);
    printf("\tFound 'graphml' structure at %s\n", buffer);
  } else {
    fprintf(stderr, "No 'graphml' structure found in file!\n");
    goto error;
  }

  /* Looking for the graph */
  graph = xml_find_element(fp, x, "graph", "id", gname, 0, -1);
  if (graph.pos < 0) {
    fprintf(stderr, "No matching graph found!\n");
    goto error;
  }
  xml_report_pos(graph, buffer, STRLEN);
  printf("\tGraph found at %s\n", buffer);

  strncpy(attributes[0], "id", STRLEN);
  strncpy(attributes[1], "edgedefault", STRLEN);
  values[0] = NULL;
  values[1] = NULL;
  xml_extract_attributes(fp, x, attributes, values, 2);
  if (values[0] == NULL) {
    fprintf(stderr, "Can't get id of graph!\n");
    goto error;
  }
  if (values[1] == NULL) {
    fprintf(stderr, "Can't get default orientation of graph!\n");
    goto error;
  }

  /* checking if graph is oriented or not */
  if (strcmp(values[1], "undirected") == 0) {
    graph_oriented = false;
  }
  else if (strcmp(values[1], "directed") == 0) {
    graph_oriented = true;
  }
  else {
    fprintf(stderr, "'edgedefault' must be either directed or undirected");
    goto error;
  }
  if (graph_oriented)
    printf("Loading oriented graph '%s'...\n", values[0]);
  else
    printf("Loading non-oriented graph '%s'...\n", values[0]);

  /* No need for graph attributes */
  free_attributes(values, 2);

  /* building indexes to nodes and edges */
  printf("First pass: getting nodes...\n");
  v_count = 0;
  lvl = 0;
  for (node = xml_find_element(fp, x, "node", "id", NULL, 0, -1);
      node.pos >= 0;
      node = xml_find_element(fp, x, "node", "id", NULL, lvl, -1)) {
    lvl += node.level;
    node.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    xml_extract_attributes(fp, x, attributes, values, 1);
    xml_report_pos(node, buffer, STRLEN);
    printf("\tFound node '%s' at %s\n", values[0], buffer);
    /* Looking if node contains a sub-graph */
    xml_position_t sub_gr = xml_find_element(fp, x, "graph", "id", NULL, 0, 0);
    if (sub_gr.pos >= 0) {
      printf("\tNode contains subgraph\n");
    }
    else {
      /* Adding node to hashmap */
      char *id = (char*)calloc(strlen(values[0]) + 1, sizeof(char));
      strncpy(id, values[0], strlen(values[0]));
      Node vertex = {id, v_count++};
      hashmap_set(map, &vertex);
    }
    lvl += sub_gr.level;
    free_attributes(values, 1);
  }
  printf("Found %ld nodes\n", v_count);
  /* Checking uniqueness of nodes */
  if (v_count != hashmap_count(map)) {
    fprintf(stderr, "Expected %ld nodes, got %ld, duplicated nodes?",
        v_count, hashmap_count(map));
    goto error;
  }

  matrix = csc_matrix_new(v_count);

  /* Pass 2: counting edges */
  printf("Second pass: counting edges...\n");
  /* Going back to beginning of graph */
  xml_jump(fp, x, graph);
  xml_find_element(fp, x, "graph", NULL, NULL, 0, 0);
  strncpy(attributes[0], "id", STRLEN);
  strncpy(attributes[1], "source", STRLEN);
  strncpy(attributes[2], "target", STRLEN);
  strncpy(attributes[3], "directed", STRLEN);
  lvl = 0;
  for (edge = xml_find_element(fp, x, "edge", "id", NULL, 0, -1);
      edge.pos >= 0;
      edge = xml_find_element(fp, x, "edge", "id", NULL, lvl, -1)) {
    lvl += edge.level;
    edge.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    bool oriented = graph_oriented;
    xml_extract_attributes(fp, x, attributes, values, 4);
    xml_report_pos(edge, buffer, STRLEN);
    printf("\tFound edge '%s' from '%s' to '%s' at %s\n",
        values[0], values[1], values[2], buffer);

    if (values[1] == NULL || values[2] == NULL) {
      fprintf(stderr, "Both 'source' and 'target'  must be defined!");
      goto error;
    }
    if (values[3] != NULL) {
      if (strcmp(values[3], "true") == 0) {
        oriented = true;
      } else if (strcmp(values[3], "false") == 0) {
        oriented = false;
      } else {
        fprintf(stderr, "'directed' must be either true or false!");
        goto error;
      }
    }

    /* Looking for the source and target nodes */
    Node n_source = {values[1], 0};
    Node n_target = {values[2], 0};
    const Node *v_source = hashmap_get(map, &n_source);
    const Node *v_target = hashmap_get(map, &n_target);
    if (v_source == NULL) {
        fprintf(stderr, "Source node '%s' is not defined!\n", values[1]);
        goto error;
    }
    if (v_target == NULL) {
        fprintf(stderr, "Target node '%s' is not defined!\n", values[2]);
        goto error;
    }
    csc_matrix_add_column(matrix, v_source->index, 1,
        v_source->label);
    if (!oriented) {
      csc_matrix_add_column(matrix, v_target->index, 1,
          v_target->label);
    }

    lvl += xml_skip_to_end(fp, x);
    free_attributes(values, 4);
  }
  csc_matrix_column_finalize(matrix);

  /* Third pass: registering edges */
  printf("Third pass: registering edges...\n");
  xml_jump(fp, x, graph);
  xml_find_element(fp, x, "graph", NULL, NULL, 0, 0);
  lvl = 0;
  for (edge = xml_find_element(fp, x, "edge", "id", NULL, 0, -1);
      edge.pos >= 0;
      edge = xml_find_element(fp, x, "edge", "id", NULL, lvl, -1)) {
    lvl += edge.level;
    edge.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    bool oriented = graph_oriented;
    xml_extract_attributes(fp, x, attributes, values, 4);
    xml_report_pos(edge, buffer, STRLEN);
    printf("\tFound edge '%s' from '%s' to '%s' at %s\n",
        values[0], values[1], values[2], buffer);

    if (values[1] == NULL || values[2] == NULL) {
      fprintf(stderr, "Both 'source' and 'target'  must be defined!");
      goto error;
      free_all(fp, x, map, matrix, attributes, values, MAXATTR);
      return NULL;
    }

    if (values[3] != NULL) {
      if (strcmp(values[3], "true") == 0) {
        oriented = true;
      } else if (strcmp(values[3], "false") == 0) {
        oriented = false;
      } else {
        fprintf(stderr, "'directed' must be either true or false!");
        goto error;
      }
    }

    /* Looking for the source and target nodes */
    Node n_source = {values[1], 0};
    Node n_target = {values[2], 0};
    const Node *v_source = hashmap_get(map, &n_source);
    const Node *v_target = hashmap_get(map, &n_target);
    if (v_source == NULL) {
      fprintf(stderr, "Source node '%s' is not defined!", values[1]);
      goto error;
    }
    if (v_target == NULL) {
      fprintf(stderr, "Target node '%s' is not defined!", values[2]);
      goto error;
    }
    size_t row = v_target->index;
    size_t col = v_source->index;
    csc_matrix_add_value(matrix, row, col, 1);
    if (!oriented) {
      csc_matrix_add_value(matrix, col, row, 1);
    }

    lvl += xml_skip_to_end(fp, x);
    free_attributes(values, 4);
  }

  // free stuff
  printf("Closing file...\n");
  r = xml_close(fp, x, true);
  if (r < 0) xml_report_error(x, r);
  free_all(fp, x, map, NULL, attributes, values, MAXATTR);
  return matrix;

error:
  free_all(fp, x, map, matrix, attributes, values, MAXATTR);
  return NULL;
}
