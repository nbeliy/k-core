#ifndef XML_H
#define XML_H
#include <stdio.h>
#include <stdbool.h>

#include "yxml.h"

/** @file
 * @brief Set of high(er) level functions for parsing XML file using yxml library
 */

/** @brief Return structure of element search
 */
typedef struct {
  long pos; /**< Stream position before the start of element */
  unsigned line; /**< Line corresponding to position */
  unsigned long byte; /**< Charachter position in the line */
  long level; /**< Level of found element, w.r.t. the level
                of starting point of search */
} xml_position_t;


/** @brief Saves current position
 *  @param x Buffer of parsed xml structure
 *  @param level level of structure
 *  @return Saved position struct
 */
xml_position_t xml_save_position(yxml_t const *x, long level);

/** @brief Jumps to previously saved position
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param pos Saved position struct
 *  @return level of position
 */
long xml_jump(FILE* fp, yxml_t *x, const xml_position_t pos);

/** Reporting and error functions */

/** @brief Prints out yxml error to stderr
 *  @param x Buffer of parsed xml structure
 *  @param r Return code of last read character
 */
void xml_report_error(yxml_t *x, yxml_ret_t r);

/** @brief Prints out to stdout the next size characters from streams and current position in the stream
 *  @param x Buffer of parsed xml structure
 *  @param r Return code of last read character
 *  @param size Number of characters to print
 */
void xml_report_str(FILE *fp, yxml_t *x, unsigned int size);

/** @brief Put into buffer the human readable coordinates in of xml_position_t
 *  @param pos xml_position_t object to report
 *  @param buffer Buffer to put report in
 *  @param size Size of the buffer
 *  @return Number of characters written
 */
int xml_report_pos(xml_position_t pos, char *buffer, size_t size);

/** @brief Prints out the error and ungrasfully exit programm
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param r Return code of last read character
 */
void xml_error(FILE *fp, yxml_t *x, yxml_ret_t r);

/** @brief Finalizes the yxml parsing and closes file
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param check Should the file be parsed to the end (true) or closed immediatly (false)
 *  @return status after closed yxml structure
 */
yxml_ret_t xml_close(FILE *fp, yxml_t *x, bool check);

/** Navigation functions */

/** @brief Advances in file until current element is closed
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param[out] Change in level: -1 unless cursor was at top level already then 0
 */
long xml_skip_to_end(FILE *fp, yxml_t *x);

/** @brief Search for the next mathing element
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param elem Name of element to search for
 *  @param attr Name of attribute to match, NULL if no attribute maching needed
 *  @param val Value of attribute to match, NULL if only presens of attribute is needed
 *  @param up How up the recursive search can go, if negative, search is unbound
 *  @param down How deep the recursive search can go, if negative, search is unbound
 *  @return Structure with position just before matching element and level of cursor. If position is negative, no matching element is found.
 */
xml_position_t xml_find_element(FILE* fp, yxml_t *x,
    const char *elem, const char *attr, const char *val,
    const int up, const int down);

/** Attrinutes extracting */

/** @brief Extract provided attributes values
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @param attr_names Array of attributes names to search
 *  @param attr_values Array of uninitialized chararray that will contain values
 *  @param size Size of attr_names and attr_values arrays
 *  @return Number of retrieved values
 */
size_t xml_extract_attributes(FILE *fp, yxml_t *x,
    char ** const attr_names, char **attr_values, const size_t size);

/** @brief Get next attribute name, must be used only after YXML_ELEMSTART or XML_ATTRSTART tokens
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @return Pointer to newly allocated chararray containing attribute name
 */
char *xml_get_attribute(FILE *fp, yxml_t *x);

/** @brief Get attribute value, must be used only after xml_get_attribute() or XML_ATTRSTART token
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @return Pointer to newly allocated chararray containing attribute value
 */
char *xml_get_attribute_val(FILE* fp, yxml_t *x);

/** @brief Extract element value, assuming element don not contain any nodes,
 * stops at YXML_ELEMEND.
 *  @param fp Pointer to opened file
 *  @param x Buffer of parsed xml structure
 *  @return Pointer to newly allocated chararray containing value
 */
char *xml_get_value(FILE *fp, yxml_t *x);

#endif /* XML_H */
