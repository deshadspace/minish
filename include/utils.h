#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <string.h>

/* String utilities */
char* trim_whitespace(char *str);
int is_empty_line(const char *str);

/* Error handling */
void print_error(const char *msg);

#endif /* UTILS_H */