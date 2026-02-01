#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64
#define MAX_PATH 256

/* Shell state structure */
typedef struct {
    char prompt[64];
    int running;
    int last_exit_status;
} ShellState;

/* Initialize and run the shell */
void shell_init(ShellState *state);
void shell_run(ShellState *state);
void shell_cleanup(ShellState *state);

/* Display prompt */
void shell_prompt(ShellState *state);

#endif /* SHELL_H */