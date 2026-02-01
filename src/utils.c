#include "utils.h"
#include <ctype.h>

char* trim_whitespace(char *str) {
    char *end;
    
    /* Trim leading space */
    while (isspace((unsigned char)*str)) {
        str++;
    }
    
    if (*str == 0) {
        return str;
    }
    
    /* Trim trailing space */
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    
    /* Write new null terminator */
    end[1] = '\0';
    
    return str;
}

int is_empty_line(const char *str) {
    if (str == NULL) {
        return 1;
    }
    
    while (*str != '\0') {
        if (!isspace((unsigned char)*str)) {
            return 0;
        }
        str++;
    }
    
    return 1;
}

void print_error(const char *msg) {
    fprintf(stderr, "minish: %s\n", msg);
}