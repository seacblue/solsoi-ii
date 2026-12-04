#include "./error.h"

#include <stdio.h>
#include <stdlib.h>

const ErrorPair error_list[] = {
    {
        ERROR_FILE_OPEN,
        "failed to open file \"%s\""
    }, {
        ERROR_LEXER_MALLOC,
        "failed to allocate %d bytes for the lexer"
    }, {
        ERROR_LEXER_REALLOC,
        "failed to reallocate %d bytes for the lexer"
    }, {
        ERROR_UNKNOWN,
        "unknown error"
    },
};

void error_throw(EnumError error_type, ...) {
    const char *error_msg = {0};
    size_t error_list_size = sizeof(error_list) / sizeof(error_list[0]);

    for (int i = 0; i < error_list_size; i ++) {
        if (error_type == error_list[i].type) {
            error_msg = error_list[i].msg;
            break;
        }
    }
    if (!error_msg) {
        error_msg = "unknown error";
    }

    fputs("[ERROR] ", stderr);
    va_list argptr;
    va_start(argptr, error_type);
    vfprintf(stderr, error_msg, argptr);
    va_end(argptr);
    exit(1);
}
