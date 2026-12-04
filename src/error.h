#ifndef ERROR_H_
#define ERROR_H_

#include <stddef.h>
#include <stdarg.h>

#define DEFAULT_ERROR_SIZE      64

typedef enum {
    ERROR_LEVEL_INFO,
    ERROR_LEVEL_WARNING,
    ERROR_LEVEL_ERROR,
    ERROR_LEVEL_FATAL
} EnumErrorLevel;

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
    EnumErrorLevel level;
    const char *msg;
} ErrorPair;

typedef struct {
    EnumErrorLevel type;
    const char *msg;
} ErrorLevelPair;

typedef struct {
    EnumErrorLevel level;
    char *msg;
    const char *file_name;
    const char *raw_line;
    size_t line, col;
    size_t len;
} Error;

typedef struct {
    Error **error_list;
    size_t error_size, max_error_size;
} ErrorManager;

void error(
    ErrorManager *em,
    EnumError error_type,
    const char *file_name,
    const char *raw_line,
    size_t line,
    size_t col,
    size_t len,
    ...);
void error_show(ErrorManager *em);

void error_manager_free(ErrorManager *em);

#endif // ERROR_H_