#include "builtins.h"
#include <stdio.h>
#include <unistd.h>
#include <limits.h>

int is_builtin(const char *cmd) {
    return (strcmp(cmd, "cd") == 0 ||
            strcmp(cmd, "exit") == 0 ||
            strcmp(cmd, "pwd") == 0 ||
            strcmp(cmd, "echo") == 0);
}

int execute_builtin(Command *cmd, ShellState *state) {
    if (strcmp(cmd->args[0], "cd") == 0) {
        return builtin_cd(cmd);
    }
    else if (strcmp(cmd->args[0], "exit") == 0) {
        return builtin_exit(cmd, state);
    }
    else if (strcmp(cmd->args[0], "pwd") == 0) {
        return builtin_pwd(cmd);
    }
    else if (strcmp(cmd->args[0], "echo") == 0) {
        return builtin_echo(cmd);
    }
    
    return 1;
}

int builtin_cd(Command *cmd) {
    const char *path;
    
    if (cmd->arg_count < 2) {
        /* No argument - go to home directory */
        path = getenv("HOME");
        if (path == NULL) {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    }
    else {
        path = cmd->args[1];
    }
    
    if (chdir(path) != 0) {
        perror("cd");
        return 1;
    }
    
    return 0;
}

int builtin_exit(Command *cmd, ShellState *state) {
    int exit_code = 0;
    
    if (cmd->arg_count > 1) {
        exit_code = atoi(cmd->args[1]);
    }
    
    state->running = 0;
    state->last_exit_status = exit_code;
    
    return exit_code;
}

int builtin_pwd(Command *cmd) {
    (void)cmd;
    
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
        return 0;
    }
    else {
        perror("pwd");
        return 1;
    }
}

int builtin_echo(Command *cmd) {
    for (int i = 1; i < cmd->arg_count; i++) {
        printf("%s", cmd->args[i]);
        if (i < cmd->arg_count - 1) {
            printf(" ");
        }
    }
    printf("\n");
    
    return 0;
}