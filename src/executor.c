#include "executor.h"
#include "builtins.h"
#include "utils.h"
#include <unistd.h>
#include <sys/wait.h>

int execute_command(Command *cmd, ShellState *state) {
    if (cmd == NULL || cmd->arg_count == 0) {
        return 0;
    }
    
    /* Check if it's a builtin command */
    if (is_builtin(cmd->args[0])) {
        return execute_builtin(cmd, state);
    }
    
    /* External command - fork and exec */
    pid_t pid = fork();
    
    if (pid < 0) {
        /* Fork failed */
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        /* Child process */
        if (execvp(cmd->args[0], cmd->args) == -1) {
            fprintf(stderr, "minish: %s: command not found\n", cmd->args[0]);
            exit(127);
        }
    }
    else {
        /* Parent process */
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        }
    }
    
    return 0;
}