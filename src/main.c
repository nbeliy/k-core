#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <argp.h>
#include <time.h>

#include "matrix.h"
#include "vector.h"
#include "algo.h"
#include "graphml.h"
#include "verbose.h"

const char *argp_program_version = "v0.1.0";
static char doc[] = "Performs k-shell decomposition of a graph from PATH\v"
  "File at PATH must be of graphml format (http://graphml.graphdrawing.org/). "
  "The graph is assummed to be undirected, in case of directed graph, "
  "calculations are based on in-degrees.";
static char args_doc[] = "PATH";

static struct argp_option options[] = {
  {"graph",  'g', "ID", 0, "Load graph ID, instead of first found one", 0},
  {"output",   'o', "FILE", 0,
   "Write decomposition to FILE", 0},
  {"verbose", 'v', 0, 0, "Increase verbosity, can be repeated", 0},
  {"quiet", 'q', 0, 0, "Decreease verbosity, can be repeated", 0},
  {"max-name", -1, "NUM", 0, "Maximum lengh of elements and attributes names, "
    "default 25", 1},
  {"max-lvl", -2, "LVL", 0, "Expected maximum nesting level of file, "
    "default 20", 1},
  { 0 }
};

struct arguments {
  char *path;
  char *graph_id;
  char *output;
  int verbosity;
  unsigned int max_len;
  unsigned int max_lvl;
};

/* Parse a single option. */
static error_t parse_opt (int key, char *arg, struct argp_state *state) {
  /* Get the input argument from argp_parse, which we
     know is a pointer to our arguments structure. */
  struct arguments *arguments = state->input;

  switch (key) {
    case 'g':
      arguments->graph_id = arg;
      break;

    case 'o':
      arguments->output = arg;
      break;

    case 'v':
      arguments->verbosity++;
      break;

    case 'q':
      arguments->verbosity--;
      break;

    case -1:
      sscanf(arg, "%u", &(arguments->max_len));
      break;

    case -2:
      sscanf(arg, "%u", &(arguments->max_lvl));
      break;

    case ARGP_KEY_ARG:
      if (state->arg_num >= 1)
        /* Too many arguments. */
        argp_usage (state);
      arguments->path = arg;
      break;

    case ARGP_KEY_END:
      if (state->arg_num < 1)
        argp_usage (state);
      break;

    default:
      return ARGP_ERR_UNKNOWN;
    }
  return 0;
}

static struct argp argp = {options, parse_opt, args_doc, doc,
                           NULL, NULL, NULL};


int main(int argc, char *argv[]) {

  struct arguments arguments;
  arguments.path = NULL;
  arguments.graph_id = NULL;
  arguments.output = NULL;
  arguments.verbosity = 0;
  arguments.max_len = 25;
  arguments.max_lvl = 20;

  argp_parse (&argp, argc, argv, 0, 0, &arguments);
  setVerbose(arguments.verbosity);

  clock_t start = clock();
  matrix_t* matrix;
  graphml_init(arguments.max_len * 8, arguments.max_lvl);

  matrix = load_graph(arguments.path, arguments.graph_id, NULL);
  logger(0, "Took %f seconds\n", (float)(clock() - start) / CLOCKS_PER_SEC);

  if (matrix == NULL) {
    fprintf(stderr, "Failed to load graph!\n");
    exit(10);
  }

  start = clock();
  float *k_deg = algo_k_core(matrix);
  logger(0, "Took %f seconds\n", (float)(clock() - start) / CLOCKS_PER_SEC);

  start = clock();
  logger(0, "Sorting nodes in shell indexes\n");
  elem_indexed_t * k_sorted = vec_sort(k_deg, matrix->n_columns);
  free(k_deg);
  logger(0, "Took %f seconds\n", (float)(clock() - start) / CLOCKS_PER_SEC);

  int core = -1;
  for (size_t i = 0; i < matrix->n_columns; i++) {
    size_t index = k_sorted[i].index;
    int value = k_sorted[i].value;
    if (value != core) {
      core = value;
      logger(0, "\nShell %d:\n\t", core);
    }
    logger(0, "'%s', ", matrix->col_label[index]);

  }
  logger(0, "\n");
  free(k_sorted);
  return 0;
}
