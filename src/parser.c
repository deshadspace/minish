#include "parser.h"
#include "utils.h"
#include <ctype.h>

Command* parse_input(char *input) {
    Command *cmd = malloc(sizeof(Command));
    if (cmd == NULL) {
        return NULL;
    }
    
    cmd->arg_count = 0;
    
    /* Trim leading/trailing whitespace */
    input = trim_whitespace(input);
    
    /* Tokenize by spaces */
    char *token = strtok(input, " \t");
    while (token != NULL && cmd->arg_count < MAX_ARGS - 1) {
        cmd->args[cmd->arg_count] = strdup(token);
        cmd->arg_count++;
        token = strtok(NULL, " \t");
    }
    
    /* NULL-terminate the args array */
    cmd->args[cmd->arg_count] = NULL;
    
    return cmd;
}

void free_command(Command *cmd) {
    if (cmd == NULL) {
        return;
    }
    
    for (int i = 0; i < cmd->arg_count; i++) {
        free(cmd->args[i]);
    }
    
    free(cmd);
}