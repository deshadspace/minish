#include "shell.h"
#include "parser.h"
#include "executor.h"
#include "utils.h"

void shell_init(ShellState *state) {
    strcpy(state->prompt, "minish> ");
    state->running = 1;
    state->last_exit_status = 0;
}

void shell_prompt(ShellState *state) {
    printf("%s", state->prompt);
    fflush(stdout);
}

void shell_run(ShellState *state) {
    char input[MAX_INPUT];
    
    while (state->running) {
        shell_prompt(state);
        
        /* Read input */
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            /* Handle EOF (Ctrl+D) */
            printf("\n");
            break;
        }
        
        /* Remove newline */
        input[strcspn(input, "\n")] = 0;
        
        /* Skip empty lines */
        if (is_empty_line(input)) {
            continue;
        }
        
        /* Parse and execute */
        Command *cmd = parse_input(input);
        if (cmd != NULL && cmd->arg_count > 0) {
            state->last_exit_status = execute_command(cmd, state);
            free_command(cmd);
        }
    }
}

void shell_cleanup(ShellState *state) {
    (void)state;
    /* Future cleanup code here */
}