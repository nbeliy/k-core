/** @file
 * @brief Parces graphml file and create sparce matrix structure
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <time.h>

#include "xml.h"
#include "graphml.h"
#include "hashmap.h"
#include "matrix.h"
#include "verbose.h"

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
    matrix_t *matrix, char **attributes, char **values, size_t size) {
  if (x != NULL) {
    xml_close(fp, x, false);
    free(x);
  }
  if (fp != NULL)
    fclose(fp);
  hashmap_free(map);
  matrix_free(matrix);
  free_attributes(values, size);
  free_attributes(attributes, size);
}

void graphml_init(unsigned long strlen, unsigned long levels) {
  assert(BUFSIZE == 0 && "graphml already initialized!");
  STRLEN = strlen;
  BUFSIZE = levels * STRLEN;

}

matrix_t *load_graph(const char *fname, const char *gname, const char *weights) {
  assert(BUFSIZE && "graphml hasn't been initialised!");
  clock_t start = clock();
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
  float default_weight = 1.;

  /* Matrix releted variables */
  matrix_t *matrix = NULL;
  size_t v_count;
  struct hashmap *map = hashmap_new(
      sizeof(Node), 0, 0, 0,
      node_hash, node_compare, NULL, NULL);
  const Node *v_source = NULL;
  const Node *v_target = NULL;

  for (size_t i = 0; i < MAXATTR; i++) {
    attributes[i] = (char*)calloc(STRLEN, sizeof(char));
  }

  fp = fopen(fname, "rb");
  if (fp == NULL) {
    logger(-2, "Can't open file at %s\n", fname);
    goto error;
  }
  yxml_init(x, x+1, BUFSIZE);

  if ((gname == NULL) || (strlen(gname) == 0)) {
    logger(0, "Searching for first Graph in %s...\n", fname);
  }
  else {
    logger(0, "Searching for Graph '%s' in %s...\n", gname, fname);
  }

  graph = xml_find_element(fp, x, "graphml", NULL, NULL, 0, 0);
  if (graph.pos >= 0) {
    xml_report_pos(graph, buffer, STRLEN);
    logger(2, "\tFound 'graphml' structure at %s\n", buffer);
  } else {
    logger(-2, "No 'graphml' structure found in file!\n");
    goto error;
  }

  if (weights) {
    xml_position_t key = xml_find_element(fp, x, "key", "id", weights, 0, 0);
    if (key.pos < 0) {
      logger(-2, "Requested key '%s' not found in file!\n",
          weights);
      goto error;
    }
    strncpy(attributes[0], "id", STRLEN);
    strncpy(attributes[1], "for", STRLEN);
    strncpy(attributes[2], "attr.name", STRLEN);
    strncpy(attributes[3], "attr.type", STRLEN);
    values[0] = NULL;
    values[1] = NULL;
    values[2] = NULL;
    values[3] = NULL;
    xml_extract_attributes(fp, x, attributes, values, 4);
    logger(1, "Found key %s (%s) for %s of type %s\n",
        values[0], values[2], values[1], values[3]);
    assert(values[1] && strcmp(values[1], "edge") == 0 &&
        "Only keys for edges are supported!");
    assert(values[3] && strcmp(values[3], "string") &&
        "Keys of type string are not supported!");
    if (strcmp(values[3], "float"))
      logger(-1, "Key values will be converted from %s to float\n",
          values[3]);
    /* Getting default */
    key = xml_find_element(fp, x, "default", NULL, NULL, 0, 0);
    if (key.pos < 0) {
      default_weight = NAN;
    }
    else {
      //YXML_CONTENT
      char *val = xml_get_value(fp, x);
      int res = sscanf(val, "%f", &default_weight);
      assert(res && "Can't parse default value for key!");
      logger(1, "Default value for key is set to %f\n", default_weight);
      free(val);
      xml_skip_to_end(fp, x);
    }
    free_attributes(values, 4);
  }

  /* Looking for the graph */
  graph = xml_find_element(fp, x, "graph", "id", gname, 0, -1);
  if (graph.pos < 0) {
    logger(-2, "No matching graph found!\n");
    goto error;
  }
  xml_report_pos(graph, buffer, STRLEN);
  logger(1, "\tGraph found at %s\n", buffer);

  strncpy(attributes[0], "id", STRLEN);
  strncpy(attributes[1], "edgedefault", STRLEN);
  values[0] = NULL;
  values[1] = NULL;
  xml_extract_attributes(fp, x, attributes, values, 2);
  if (values[0] == NULL) {
    logger(-2, "Can't get id of graph!\n");
    goto error;
  }
  if (values[1] == NULL) {
    logger(-2, "Can't get default orientation of graph!\n");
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
    logger(-2, "'edgedefault' must be either directed or undirected");
    goto error;
  }
  if (graph_oriented)
    logger(0, "\tLoading oriented graph '%s'...\n", values[0]);
  else
    logger(0, "\tLoading non-oriented graph '%s'...\n", values[0]);

  /* No need for graph attributes */
  free_attributes(values, 2);

  /* building indexes to nodes and edges */
  logger(1, "\tFirst pass: getting nodes...\n");
  v_count = 0;
  lvl = 0;
  for (node = xml_find_element(fp, x, "node", "id", NULL, 0, -1);
      node.pos >= 0;
      node = xml_find_element(fp, x, "node", "id", NULL, lvl, -1)) {
    lvl += node.level;
    node.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    xml_extract_attributes(fp, x, attributes, values, 1);
    xml_report_pos(node, buffer, STRLEN);
    logger(2, "\t\tFound node '%s' at %s\n", values[0], buffer);
    /* Looking if node contains a sub-graph */
    xml_position_t sub_gr = xml_find_element(fp, x, "graph", "id", NULL, 0, 0);
    if (sub_gr.pos >= 0) {
      logger(2, "\t\tNode contains subgraph\n");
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
  logger(1, "\tFound %ld nodes\n", v_count);
  /* Checking uniqueness of nodes */
  if (v_count != hashmap_count(map)) {
    logger(-2, "Expected %ld nodes, got %ld, duplicated nodes?",
        v_count, hashmap_count(map));
    goto error;
  }

  matrix = matrix_new(v_count);
  /* Storing nodes labels */
  size_t i = 0;
  while (hashmap_iter(map, &i, (void **)&v_source)) {
    matrix_column_add(matrix, v_source->index, 0, v_source->label);
  }

  /* Pass 2: counting edges */
  logger(1, "\tSecond pass: counting edges...\n");
  /* Going back to beginning of graph */
  xml_jump(fp, x, graph);
  xml_find_element(fp, x, "graph", NULL, NULL, 0, 0);
  strncpy(attributes[0], "id", STRLEN);
  strncpy(attributes[1], "source", STRLEN);
  strncpy(attributes[2], "target", STRLEN);
  strncpy(attributes[3], "directed", STRLEN);
  lvl = 0;
  for (edge = xml_find_element(fp, x, "edge", NULL, NULL, 0, -1);
      edge.pos >= 0;
      edge = xml_find_element(fp, x, "edge", NULL, NULL, lvl, -1)) {
    lvl += edge.level;
    edge.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    bool oriented = graph_oriented;
    xml_extract_attributes(fp, x, attributes, values, 4);
    xml_report_pos(edge, buffer, STRLEN);
    logger(2, "\t\tFound edge '%s' from '%s' to '%s' at %s\n",
        values[0], values[1], values[2], buffer);

    if (values[1] == NULL || values[2] == NULL) {
      logger(-2, "Both 'source' and 'target'  must be defined!");
      goto error;
    }
    if (values[3] != NULL) {
      if (strcmp(values[3], "true") == 0) {
        oriented = true;
      } else if (strcmp(values[3], "false") == 0) {
        oriented = false;
      } else {
        logger(-2, "'directed' must be either true or false!");
        goto error;
      }
    }

    /* Looking for the source and target nodes */
    Node n_source = {values[1], 0};
    Node n_target = {values[2], 0};
    v_source = hashmap_get(map, &n_source);
    v_target = hashmap_get(map, &n_target);
    if (v_source == NULL) {
        logger(-2, "Source node '%s' is not defined!\n", values[1]);
        goto error;
    }
    if (v_target == NULL) {
        logger(-2, "Target node '%s' is not defined!\n", values[2]);
        goto error;
    }
    lvl += xml_skip_to_end(fp, x);
    matrix_column_add(matrix, v_source->index,
                      1, v_source->label);
    if (!oriented) {
      matrix_column_add(matrix, v_target->index,
                        1, v_target->label);
    }

    free_attributes(values, 4);
  }
  matrix_column_finalize(matrix);

  /* Third pass: registering edges */
  logger(1, "\tThird pass: registering edges...\n");
  xml_jump(fp, x, graph);
  xml_find_element(fp, x, "graph", NULL, NULL, 0, 0);
  lvl = 0;
  for (edge = xml_find_element(fp, x, "edge", NULL, NULL, 0, -1);
      edge.pos >= 0;
      edge = xml_find_element(fp, x, "edge", NULL, NULL, lvl, -1)) {
    lvl += edge.level;
    edge.level = lvl; /* Ugly, but I want to show the nesting level in graph */

    bool oriented = graph_oriented;
    xml_extract_attributes(fp, x, attributes, values, 4);
    xml_report_pos(edge, buffer, STRLEN);
    logger(2, "\t\tFound edge '%s' from '%s' to '%s' at %s\n",
        values[0], values[1], values[2], buffer);

    if (values[1] == NULL || values[2] == NULL) {
      logger(-2, "Both 'source' and 'target'  must be defined!");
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
        logger(-2, "'directed' must be either true or false!");
        goto error;
      }
    }

    /* Looking for the source and target nodes */
    Node n_source = {values[1], 0};
    Node n_target = {values[2], 0};
    v_source = hashmap_get(map, &n_source);
    v_target = hashmap_get(map, &n_target);
    if (v_source == NULL) {
      logger(-2, "Source node '%s' is not defined!", values[1]);
      goto error;
    }
    if (v_target == NULL) {
      logger(-2, "Target node '%s' is not defined!", values[2]);
      goto error;
    }
    size_t row = v_target->index;
    size_t col = v_source->index;

    float w = default_weight;
    /* Getting edge weight */
    if (weights) {
      xml_position_t data = xml_find_element(fp, x, "data", "key", weights, 0, 0);
      if (data.pos >= 0) {
        char *val = xml_get_value(fp, x);
        int res = sscanf(val, "%f", &w);
        assert(res && "Can't parse value for data!");
        lvl += xml_skip_to_end(fp, x);
        logger(2, "\t\tWeight: %f\n", w);
      }
      else {
        lvl += data.level;
      }
    } else {
      lvl += xml_skip_to_end(fp, x);
    }

    assert(!isnan(w) && "Weight is not defined!");
    matrix_value_add(matrix, row, col, w);
    if (!oriented) {
      matrix_value_add(matrix, col, row, w);
    }

    free_attributes(values, 4);
  }

  // free stuff
  logger(2, "\tClosing file...\n");
  r = xml_close(fp, x, true);
  if (r < 0) xml_report_error(x, r);
  free_all(fp, x, map, NULL, attributes, values, MAXATTR);
  logger(0, "Graph loaded (took %f seconds)\n",
         (float)(clock() - start) / CLOCKS_PER_SEC);
  return matrix;

error:
  free_all(fp, x, map, matrix, attributes, values, MAXATTR);
  return NULL;
}

FILE * save_init(const char* path) {
  logger(1, "Opening %s for writing\n", path);
  FILE *fp = fopen(path, "w");
  assert(fp && "Can't open file for writing!");
  logger(2, "Writing preambual\n");
  fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
  fprintf(fp, "<graphml xmlns=\"http://graphml.graphdrawing.org/xmlns\""
      "  xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\n");
  fprintf(fp, "xsi:schemaLocation=\"http://graphml.graphdrawing.org/xmlns "
          "http://graphml.graphdrawing.org/xmlns/1.0/graphml.xsd\">\n");

  return fp;
}

void save_close(FILE *fp) {
  fprintf(fp, "</graphml>");
  fclose(fp);
}

void save_key(FILE *fp, const char *id, const char *type, const char* name) {
  logger(2, "Saving key %s (%s) for %s\n", id, name, type);
  fprintf(fp, "<key id=\"%s\" for=\"%s\" attr.name=\"%s\" "
              "attr.type=\"float\" />\n", id, type, name);
}

void save_graph(FILE *fp, matrix_t *graph, const char *name,
                const char *edge_key,
                const char *node_key, const float *node_data) {
  logger(1, "Saving graph %s with %lu nodes and %lu edges\n",
         name, graph->n_columns, graph->n_values);
  fprintf(fp, "  <graph id=\"%s\" edgedefault=\"directed\">\n", name);
  logger(2, "Saving nodes...\n");
  if (node_key) {
    for (size_t col = 0; col < graph->n_columns; col ++) {
      fprintf(fp, "    <node id=\"%s\">\n", graph->col_label[col]);
      fprintf(fp, "      <data key=\"%s\">%f</data>\n", node_key, node_data[col]);
      fprintf(fp, "    </node>\n");
    }
  } else {
    for (size_t col = 0; col < graph->n_columns; col ++) {
      fprintf(fp, "    <node id=\"%s\"/>\n", graph->col_label[col]);
    }
  }
  logger(2, "Saving edges...\n");
  if (edge_key) {
    for (size_t col = 0; col < graph->n_columns; col ++)
      for (size_t row = graph->col_pointer[col];
           row < graph->col_pointer[col + 1];
           row ++) {
        fprintf(fp, "    <edge source=\"%s\" target=\"%s\">\n",
                graph->col_label[col],
                graph->col_label[graph->row_index[row]]);
        fprintf(fp, "      <data key=\"%s\">%f</data>\n", edge_key, graph->v[row]);
        fprintf(fp, "    </edge>\n");
      }
  } else {
    for (size_t col = 0; col < graph->n_columns; col ++)
      for (size_t row = graph->col_pointer[col];
           row < graph->col_pointer[col + 1];
           row ++) {
        fprintf(fp, "    <edge source=\"%s\" target=\"%s\"/>\n",
                graph->col_label[col],
                graph->col_label[graph->row_index[row]]);
      }

  }
  logger(2, "Finalizing graph...\n");
  fprintf(fp, "  </graph>\n");
}
