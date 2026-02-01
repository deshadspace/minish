/* test_parser.c - Basic parser tests */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../include/parser.h"

void test_simple_command() {
    char input[] = "ls -la";
    Command *cmd = parse_input(input);
    
    assert(cmd != NULL);
    assert(cmd->arg_count == 2);
    assert(strcmp(cmd->args[0], "ls") == 0);
    assert(strcmp(cmd->args[1], "-la") == 0);
    
    free_command(cmd);
    printf("✓ test_simple_command passed\n");
}

void test_whitespace_handling() {
    char input[] = "   echo    hello   world   ";
    Command *cmd = parse_input(input);
    
    assert(cmd != NULL);
    assert(cmd->arg_count == 3);
    assert(strcmp(cmd->args[0], "echo") == 0);
    assert(strcmp(cmd->args[1], "hello") == 0);
    assert(strcmp(cmd->args[2], "world") == 0);
    
    free_command(cmd);
    printf("✓ test_whitespace_handling passed\n");
}

void test_single_command() {
    char input[] = "pwd";
    Command *cmd = parse_input(input);
    
    assert(cmd != NULL);
    assert(cmd->arg_count == 1);
    assert(strcmp(cmd->args[0], "pwd") == 0);
    
    free_command(cmd);
    printf("✓ test_single_command passed\n");
}

int main() {
    printf("Running parser tests...\n");
    
    test_simple_command();
    test_whitespace_handling();
    test_single_command();
    
    printf("\nAll parser tests passed!\n");
    return 0;
}