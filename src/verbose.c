#include "verbose.h"
#include <stdarg.h>
#include <stdio.h>

int Verbose = 0;

void setVerbose(int level) {
    Verbose = level;
}

int logger(int level, const char * restrict format, ...) {
    int ret = 0;
    if( level > Verbose )
        return ret;

    va_list args;
    va_start(args, format);
    if (level >= 0)
      ret = vfprintf(stdout, format, args);
    else
      ret = vfprintf(stderr, format, args);
    va_end(args);

    return ret;
}
