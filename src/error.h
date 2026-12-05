#ifndef ERROR_H_
#define ERROR_H_

#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>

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
    ERROR_LEXER_UNEXPECTED_TOKEN,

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
    EnumError type;
    EnumErrorLevel level;
    char *msg;
    const char *file_name;
    const char *raw_line;
    size_t line, col;
    size_t len;
} Error;

typedef struct {
    Error **error_list;
    size_t error_list_size, max_error_list_size;
} ErrorManager;

void error_manager_init(ErrorManager *em);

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
bool error_has_type(ErrorManager *em, EnumError type);
size_t error_count_type(ErrorManager *em, EnumError type);
bool error_has_level(ErrorManager *em, EnumErrorLevel level);
size_t error_count_level(ErrorManager *em, EnumErrorLevel level);
bool error_has_level_higher_or_equal_than(ErrorManager *em, EnumErrorLevel level);
size_t error_count_level_higher_or_equal_than(ErrorManager *em, EnumErrorLevel level);

void error_manager_free(ErrorManager *em);

#endif // ERROR_H_