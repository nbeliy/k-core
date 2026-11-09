#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "xml.h"

#define STRLEN 4096

/* Private functions */

/** @file */

/** @internal
 * Compares current element with provided element name, attribute and value.
 * Supposed to be called immediately after YXML_ELEMSTART token.
 * Returns cursor to initial position, so all attributes can be parsed again.
 * @endinternal
 */
bool compare_element(FILE* fp, yxml_t *x, const char *elem,
                     const char *attr, const char *val) {
  char *el_attr = NULL, *el_val = NULL;
  bool matches = false;
  xml_position_t pos;

  /* Element name mismatch */
  if (strcmp(x->elem, elem))
    return false;

  if (attr == NULL)
    return true;

  pos = xml_save_position(x, 0);
  pos.pos -= 1;
  while (!matches && (el_attr = xml_get_attribute(fp, x))) {
    el_val = xml_get_attribute_val(fp, x);
    if (strcmp(attr, el_attr) == 0) {
      if (val == NULL) {
        matches = true;
      } else {
        if (strcmp(val, el_val) == 0) {
          matches = true;
        }
      }
    }
    free(el_attr);
    free(el_val);
  }

  xml_jump(fp, x, pos);
  return matches;
}

/* Reporting and error functions */

/** Saves current position
 */
xml_position_t xml_save_position(yxml_t const *x, long level){
  xml_position_t pos = {
    x->total,
    x->line,
    x->byte,
    level
    };
  return pos;
}

/** @internal Jumps to previously saved position
 */
long xml_jump(FILE* fp, yxml_t *x, const xml_position_t pos) {
  fseek(fp, pos.pos, SEEK_SET);
  x->byte = pos.byte;
  x->line = pos.line;
  x->total = pos.pos;
  return pos.level;
}

/** @internal Prints out yxml error to stderr */
void xml_report_error(yxml_t *x, yxml_ret_t r) {
  switch (r) {
    case YXML_EEOF:
      fprintf(stderr, "(%u:%lu):E%d Unexpected EOF\n",
          x->line, x->byte, r);
      break;
    case YXML_EREF:
      fprintf(stderr, "(%u:%lu):E%d Invalid character or "
          "entity reference (&whatever;)\n",
          x->line, x->byte, r);
      break;
    case YXML_ECLOSE:
      fprintf(stderr, "(%u:%lu):E%d Close tag does not match open tag\n",
          x->line, x->byte, r);
      break;
    case YXML_ESTACK:
      fprintf(stderr, "(%u:%lu):E%d Stack overflow (too deeply nested tags"
          " or too long element/attribute name)\n",
          x->line, x->byte, r);
      break;
    case YXML_ESYN:
      fprintf(stderr, "(%u:%lu):E%d Syntax error (unexpected byte)\n",
          x->line, x->byte, r);
      break;
    default:
      fprintf(stderr, "(%u:%lu):E%d Undefined error\n",
          x->line, x->byte, r);
      break;
  }
}

/** @internal
 * Prints out to stdout the next size characters from streams and current position in the stream.
 * The cursor is returned to original position so this function is transparent for yxml. Can be used for debugging to show the position of cursor and the next
 * symbols that will be read by yxml.
 * @endinternal
 */
void xml_report_str(FILE *fp, yxml_t *x, unsigned int size) {
  long pos = ftell(fp);
  char *str = (char *)calloc(size + 1, sizeof(char));
  fgets(str, size + 1, fp);
  printf("(%u:%lu): '%s'\n", x->line, x->byte, str);
  free(str);
  fseek(fp, pos, SEEK_SET);
}

/** Prints out the error and ungrasfully exit programm.
 * No memory is liberated, but file will be closed.
 */
void xml_error(FILE *fp, yxml_t *x, yxml_ret_t r) {
  xml_report_error(x, r);
  fclose(fp);
  exit(r);
}

/** Put into buffer the human readable coordinates in of xml_position_t
 */
int xml_report_pos(xml_position_t pos, char *buffer, size_t size) {
  return snprintf(buffer, size, "(%u:%lu, level %ld)",
      pos.line, pos.byte, pos.level - 1);
}

/** @internal
 * Finalizes the yxml parsing and closes file.
 * If check is true, then finalize the yxml, report error (if any),
 * and closes the file. Overwise just closes the file.
 * Do not liberate yxml buffer!
 */
yxml_ret_t xml_close(FILE *fp, yxml_t *x, bool check) {
  char ch;
  yxml_ret_t r = 0;

  if (check) {
    while ((ch = fgetc(fp)) != EOF && r >= 0){
      r = yxml_parse(x, ch);
    }
    if (r >= 0)
      r = yxml_eof(x);
  }
  return r;
}

/* Navigation functions */

/** @internal
 * Advances in file until current element is closed
 *  Reads the file intill the YXML_ELEMEND token corresponding to
 *  current element.
 *  Returns -1 if reached end of current element, or 0 if current element
 *  is not defined (root of XML).
 */
long xml_skip_to_end(FILE *fp, yxml_t *x) {
  char ch;
  yxml_ret_t r;
  long el_count = 0;

  if (strcmp(x->elem, "") == 0) return 0;

  while (el_count >= 0){
    ch = fgetc(fp);
    r = yxml_parse(x, ch);
    if (r < 0) xml_error(fp, x, r);

    switch (r) {
      case YXML_ELEMSTART:
        el_count += 1;
        break;
      case YXML_ELEMEND:
        el_count -= 1;
        break;
      default:
        break;
    }
  }

  return el_count;
}


/** @internal
 * Search for the next mathing element.
 * Elements are matched by element name and optionally by attribute
 * name and value.
 *
 * If attr is NULL, will match any element with given name.
 * If val is NULL, will match any elements with name and having attribute in attr
 * The search are recursive within layers between [up, down], up going towards root. Negative up or down will make unbounded search.
 *
 * Returns position just before the element (so it can be re-read if needed),
 * and the layer level relative to initial cursor position, where cursor
 * is after the search.
 *
 * For ex.
 *  xml_find_element(..., 0, 0) will search for elements in the same layer only
 *  xml_find_element(..., 0, 1) will search for elements in current layer and one layer below
 *  xml_find_element(..., 0, -1) will search for elements in current layer and all layers below
 *
 * Search will stop when bypassing up limit (or EOF), in which case the returned
 * position will be -1.
 */
xml_position_t xml_find_element(FILE* fp, yxml_t *x,
    const char *elem, const char *attr, const char *val,
    const int up, const int down) {

  char ch;
  yxml_ret_t r;
  bool found = false, search = true;
  xml_position_t position = xml_save_position(x, 0);

  while (search && (ch = fgetc(fp)) != EOF) {
    /* Saving last encountered '<' */
    if (ch == '<')
      position = xml_save_position(x, position.level);

    r = yxml_parse(x, ch);
    if (r < 0) xml_error(fp, x, r);

    switch (r) {
      case YXML_ELEMSTART:
        /* Going down one level */
        position.level +=1;
        //printf("(%u:%lu): Testing '%s': ", x->line, x->byte, x->elem);
        if (compare_element(fp, x, elem, attr, val)) {
          //printf("passed (%ld)\n", position.level);
          found = true;
          search = false;
        } else if (down >= 0 && position.level > down){
            /* Skipping the element */
            position.level += xml_skip_to_end(fp, x);
        }
        break;
      case YXML_ELEMEND:
        /* Going up one level if not alrady at top */
        if (strcmp(x->elem, "") != 0)
          position.level -=1;
        if (up >= 0 && -position.level > up){
          /* Stopping the search */
          search = false;
        }
      default:
          break;
    }
  }

  if (!found)
    position.pos = -1;
  return position;
}

/* Attributes extracting */

/** @internal
 * Extract provided attributes values.
 * The attributes to extract are passed in attr_names array of *char, and
 * corresponding values are placed in attr_values array of *char.
 * All elements in attr_values sould be set to NULL, they will be allocated
 * by call to xml_get_attribute. All not found attributes will remain NULL.
 *
 * Returns number of succesfully extracted attribute values.
 *
 * Freeing this attr_values array is responsability of user.
 */
size_t xml_extract_attributes(FILE *fp, yxml_t *x,
    char ** const attr_names, char **attr_values, size_t size) {
  size_t count = 0;
  char *val, *attr;
  bool found;
  /* Testing uninitialized values */
  for (size_t i = 0; i < size; i++)
    assert(attr_values[i] == NULL
        && "Attributes values should be not initialized!");
  while ((count < size) && (attr = xml_get_attribute(fp, x))) {
    found = false;
    val = xml_get_attribute_val(fp, x);
    for (size_t i = 0; i < size; i++) {
      if (strcmp(attr, attr_names[i]) == 0) {
        if (attr_values[i] == NULL) {
          attr_values[i] = val;
          found = true;
          count ++;
          break;
        } else {
          fprintf(stderr, "(%u:%lu):W: Repeated attribute '%s', "
              "new value is ignored!\n", x->line, x->byte, attr);
        }
      }
    }
    free(attr);
    if (!found)
      free(val);
  }
  return count;
}

/** @internal
 * Get next attribute name, must be used only after YXML_ELEMSTART or XML_ATTRSTART tokens.
 * Returns newly allocated chararray of size STRLEN. Freeing it is responsability of user.
. Freeing it is responsability of user.*/
char *xml_get_attribute_val(FILE* fp, yxml_t *x) {

  char ch;
  yxml_ret_t r;
  size_t attr_len = 0;
  char *attrval = (char *)calloc(STRLEN, sizeof(char));
  do {
    ch = fgetc(fp);
    r = yxml_parse(x, ch);
    switch(r) {
      case YXML_ATTRVAL:
        attr_len += strlen(x->data);
        assert(attr_len < STRLEN);
        strncat(attrval, x->data, 8);
        break;
      case YXML_ATTREND:
        break;
      case YXML_OK:
        break;
      default:
        xml_error(fp, x, r);
    }
  } while(r != YXML_ATTREND);
  return attrval;
}

/** @internal
 * Get next attribute name, must be used only after YXML_ELEMSTART or XML_ATTRSTART tokens.
 *  Returns newly allocated chararray of size STRLEN. Freeing it is responsability of user.
 */
char *xml_get_attribute(FILE *fp, yxml_t *x) {
  char ch;
  yxml_ret_t r;
  bool search = true;
  char *attr = NULL;
  while (search) {
    ch = fgetc(fp);
    if (ch == '/' || ch == '>') {
      /* If no attribute found, unwind to the last caracter */
      fseek(fp, -1, SEEK_CUR);
      break;
    }
    r = yxml_parse(x, ch);
    switch(r) {
      case YXML_ATTRSTART:
        attr = (char *)calloc(yxml_symlen(x, x->attr) + 1, sizeof(char));
        strncat(attr, x->attr, yxml_symlen(x, x->attr));
        search = false;
        break;
      case YXML_OK:
        break;
      default:
        xml_error(fp, x, r);
        break;
    }
  }
  return attr;
}

/** @internal
 * Get value of element, assuming each element contains either text or node,
 * but not both. Stops at YXML_ELEMEND. Raises error if YXML_ELEMSTART is encountere
 */
char *xml_get_value(FILE *fp, yxml_t *x) {
  char *res = (char*)malloc(STRLEN * sizeof(char));
  size_t size = 0;
  size_t data_len;
  char ch;
  yxml_ret_t r;

  do {
    ch = fgetc(fp);
    r = yxml_parse(x, ch);

    if (r < 0)
      xml_error(fp, x, r);

    switch (r) {
      case YXML_CONTENT:
        data_len = strlen(x->data);
        assert(size + data_len < STRLEN && "Content buffer overflow!");
        memcpy(res + size, x->data, data_len * sizeof(char));
        size += data_len;
        break;
      case YXML_ELEMSTART:
        xml_error(fp, x, r);
        break;
      default:
        break;
    }
  } while (r != YXML_ELEMEND);
  res[size] = '\0';

  res = realloc(res, (size + 1) * sizeof(char));
  return res;
}
