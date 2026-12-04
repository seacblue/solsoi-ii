#ifndef ERROR_H_
#define ERROR_H_

#include <stdarg.h>

typedef enum {
    // File
    ERROR_FILE_OPEN,
    
    // Lexer
    ERROR_LEXER_MALLOC,
    ERROR_LEXER_REALLOC,

    ERROR_UNKNOWN
} EnumError;

typedef struct {
    EnumError type;
    const char *msg;
} ErrorPair;

void error_throw(EnumError error_type, ...);

#endif // ERROR_H_