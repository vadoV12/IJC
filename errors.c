// errors.c
// Řešení IJC-DU1, příklad b), 9.3.2025
// Autor: Andrej Vadovsky,xvadova00,FIT

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "errors.h"

void warning(const char *fmt, ...)
{
    va_list args;
    va_start(args,fmt);
    fprintf(stderr,"Warning: ");
    vfprintf(stderr,fmt,args);
    va_end(args);
}
void error_exit(const char *fmt, ...)
{
    va_list args;
    va_start(args,fmt);
    fprintf(stderr,"Error: ");
    vfprintf(stderr,fmt,args);
    va_end(args);
    exit(1);
}