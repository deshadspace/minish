#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"
#include "shell.h"

/* Execute a parsed command */
int execute_command(Command *cmd, ShellState *state);

#endif /* EXECUTOR_H */