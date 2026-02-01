#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 64

/* Command structure */
typedef struct {
    char *args[MAX_ARGS];
    int arg_count;
} Command;

/* Parse input line into command structure */
Command* parse_input(char *input);

/* Free command structure */
void free_command(Command *cmd);

#endif /* PARSER_H */