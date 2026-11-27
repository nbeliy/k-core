#ifndef VERBOSE_H
#define VERBOSE_H

/* Inspired/taken from
 * https://stackoverflow.com/questions/36095915/implementing-verbose-in-c
 */

/** @brief Print messages depending verbosity level
 * @param level Message level
 * @param restrict Format of message, same as for printf
 * @param ... Arguments with data to print
 * @return Number of characters printed
 *
 * Negative level messages are always sent to stderr
 */

int logger(int level, const char * restrict format, ...);

void setVerbose(int level);

#endif
