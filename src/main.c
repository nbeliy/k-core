#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "/opt/local/include/libmxml4/mxml.h"
#include "include/hashmap.h"

struct Node {
    char *name;
    int index;
};

struct Vertex {
  /* Label of vertex */
    char *label;
  /* Index to the start of data */
    int index;
};

struct Edge {
  /* Label of the edge */
  char *label;
  /* Weight of the edge */
  float weight;
};

int user_compare(const void *a, const void *b, void *udata) {
    const struct Node *ua = a;
    const struct Node *ub = b;
    return strcmp(ua->name, ub->name);
}

uint64_t user_hash(const void *item, uint64_t seed0, uint64_t seed1) {
    const struct Node *user = item;
    return hashmap_sip(user->name, strlen(user->name), seed0, seed1);
}


void print_element(mxml_node_t *node) {
  const char *elemname = mxmlGetElement(node);
  printf("%s:\n", elemname);

  size_t i, count;
  for (i = 0, count = mxmlElementGetAttrCount(node); i < count; i ++)
  {
    const char *attrname, *attrvalue;

    attrvalue = mxmlElementGetAttrByIndex(node, i, &attrname);

    printf("    %s=\"%s\"\n", attrname, attrvalue);
  }
}


int main(int argc, char *argv[]) {
  assert(argc >= 2);
  mxml_node_t *root = NULL,
              *graph = NULL,
              *node = NULL,
              *first_child = NULL;
  int v_count = 0, e_count = 0;

  struct hashmap *map = hashmap_new(sizeof(struct Node),
                                    0, 0, 0,
                                    user_hash,
                                    user_compare, NULL, NULL);

  root = mxmlLoadFilename(/*top*/NULL, NULL, argv[1]);
  if (argc > 2) {
    printf("Searching for Graph '%s'...\n", argv[2]);
    graph = mxmlFindElement(root, root, "graph",
                            "id", argv[2], MXML_DESCEND_ALL);
  }
  else {
    printf("Searching for first Graph...");
    graph = mxmlFindElement(root, root, "graph",
                            NULL, NULL, MXML_DESCEND_ALL);

  }

  assert(graph != NULL && "No graph found!");
  print_element(graph);

  first_child = mxmlGetFirstChild(graph);
  assert(first_child != NULL && "Graph has no children!");

  for (node = first_child; node != NULL;
       node = mxmlWalkNext(node, graph, MXML_DESCEND_NONE)) {

    const char *elemname = mxmlGetElement(node);
    if (elemname == NULL)
      continue;
    if (strncmp(elemname, "node", 4) == 0) {
      print_element(node);
      struct Node *vertex = (struct Node*)malloc(sizeof(struct Node));
      const char *name = mxmlElementGetAttr(node, "id");
      const int chars = strlen(name) + 1;
      char *copy_name = (char*)malloc(sizeof(char) * chars);
      strncpy(copy_name, name, chars);

      printf("Adding %s\n", copy_name);
      vertex->name = copy_name;
      vertex->index = v_count;

      hashmap_set(map, vertex);
      v_count += 1;
    } else if (strncmp(elemname, "edge", 4) == 0) {
      print_element(node);
      e_count += 1;
    }
  }

  assert(hashmap_count(map) == v_count &&
      "Vertices counts mismuch, duplicated entires?");

  // Allocating sparce matrix
  struct Vertex *vertex_indexes = 
    (struct Vertex *)malloc(sizeof(struct Vertex) * v_count);
  int *column_indexes = (int *)malloc(sizeof(int) * e_count);
  struct Edge *edge_values =
    (struct Edge *)malloc(sizeof(struct Edge) * e_count);

  printf("\n-- iterate over all users (hashmap_iter) --\n");
  size_t iter = 0;
  void *item;
  while (hashmap_iter(map, &iter, &item)) {
      const struct Node *user = item;
      printf("%lu %s (index=%d)\n", iter, user->name, user->index);
      vertex_indexes[user->index] = (struct Vertex){user->name, 0};
  }

  // Second pass
  for (node = first_child; node != NULL;
       node = mxmlWalkNext(node, graph, MXML_DESCEND_NONE)) {

    const char *elemname = mxmlGetElement(node);
    if (elemname == NULL)
      continue;
    // Now getting only edges
    if (strncmp(elemname, "edge", 4) == 0) {
      struct Node *vertex = (struct Node*)malloc(sizeof(struct Node));
      const char *name = mxmlElementGetAttr(node, "id");
      const int chars = strlen(name) + 1;
      char *copy_name = (char*)malloc(sizeof(char) * chars);
      strncpy(copy_name, name, chars);
    }
  }
  return 0;
}
