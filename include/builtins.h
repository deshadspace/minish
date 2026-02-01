#ifndef BUILTINS_H
#define BUILTINS_H

#include "parser.h"
#include "shell.h"

/* Check if command is a builtin */
int is_builtin(const char *cmd);

/* Execute builtin command */
int execute_builtin(Command *cmd, ShellState *state);

/* Individual builtin implementations */
int builtin_cd(Command *cmd);
int builtin_exit(Command *cmd, ShellState *state);
int builtin_pwd(Command *cmd);
int builtin_echo(Command *cmd);

#endif /* BUILTINS_H */