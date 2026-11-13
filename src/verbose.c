#include "verbose.h"
#include <stdarg.h>
#include <stdio.h>

int Verbose = 0;

void setVerbose(int level) {
    Verbose = level;
}

int logger(int level, const char * restrict format, ...) {
    if( level > Verbose )
        return 0;

    va_list args;
    va_start(args, format);
    int ret = vprintf(format, args);
    va_end(args);

    return ret;
}
