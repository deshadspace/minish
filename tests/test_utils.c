/* test_utils.c - Basic utility tests */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../include/utils.h"

void test_trim_whitespace() {
    char test1[] = "   hello   ";
    char *result1 = trim_whitespace(test1);
    assert(strcmp(result1, "hello") == 0);
    
    char test2[] = "world";
    char *result2 = trim_whitespace(test2);
    assert(strcmp(result2, "world") == 0);
    
    char test3[] = "  ";
    char *result3 = trim_whitespace(test3);
    assert(strcmp(result3, "") == 0);
    
    printf("✓ test_trim_whitespace passed\n");
}

void test_is_empty_line() {
    assert(is_empty_line("") == 1);
    assert(is_empty_line("   ") == 1);
    assert(is_empty_line("\t\n") == 1);
    assert(is_empty_line("hello") == 0);
    assert(is_empty_line("  hello  ") == 0);
    assert(is_empty_line(NULL) == 1);
    
    printf("✓ test_is_empty_line passed\n");
}

int main() {
    printf("Running utility tests...\n");
    
    test_trim_whitespace();
    test_is_empty_line();
    
    printf("\nAll utility tests passed!\n");
    return 0;
}