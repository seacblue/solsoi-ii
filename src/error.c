#include "./error.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_ERROR_SIZE      64
#define ERROR_MSG_LENGTH        1024

const ErrorLevelPair error_level_list[] = {
    { ERROR_LEVEL_INFO,     "INFO" }, 
    { ERROR_LEVEL_WARNING,  "WARNING" }, 
    { ERROR_LEVEL_ERROR,    "ERROR" }, 
    { ERROR_LEVEL_FATAL,    "FATAL" }, 
};

const ErrorPair error_list[] = {
    {
        ERROR_FILE_OPEN, ERROR_LEVEL_FATAL,
        "failed to open file '%s'"
    }, {
        ERROR_LEXER_MALLOC, ERROR_LEVEL_FATAL,
        "lexer: failed to allocate %zu bytes"
    }, {
        ERROR_LEXER_REALLOC, ERROR_LEVEL_FATAL,
        "lexer: failed to reallocate %zu bytes"
    }, {
        ERROR_LEXER_UNEXPECTED_TOKEN, ERROR_LEVEL_ERROR,
        "lexer: unexpected token '%s'"
    }, {
        ERROR_UNKNOWN, ERROR_LEVEL_FATAL,
        "unknown error"
    },
};

#define max(x, y) \
    ((x) > (y) ? (x) : (y))

static size_t num_places(size_t n) {
    int r = 1;
    while (n > 9) {
        n /= 10;
        r ++;
    }
    return r;
}

void error_manager_init(ErrorManager *em) {
    em->error_list_size = 0;
    em->max_error_list_size = DEFAULT_ERROR_SIZE;
    em->error_list = malloc(sizeof(Error*) * em->max_error_list_size);
}

void error(
    ErrorManager *em,
    EnumError error_type,
    const char *file_name,
    const char *raw_line,
    size_t line,
    size_t col,
    size_t len,
    ...) {

    Error *new_error = malloc(sizeof(Error));
    if (!new_error) {
        // Do not expect this...
        error_show(em);
        exit(1);
    }
    *new_error = (Error) {
        .type = error_type,
        .level = ERROR_LEVEL_INFO,
        .msg = malloc(ERROR_MSG_LENGTH),
        .file_name = file_name,
        .raw_line = raw_line,
        .line = line,
        .col = col,
        .len = len
    };
    
    const char *error_msg = {0};
    size_t error_list_size = sizeof(error_list) / sizeof(error_list[0]);

    for (int i = 0; i < error_list_size; i ++) {
        if (error_type == error_list[i].type) {
            error_msg = error_list[i].msg;
            new_error->level = error_list[i].level;
            break;
        }
    }
    if (!error_msg) {
        error_msg = "unknown error";
    }

    va_list argptr;
    va_start(argptr, len);
    vsprintf_s(new_error->msg, ERROR_MSG_LENGTH, error_msg, argptr);
    va_end(argptr);

    if (em->error_list_size == em->max_error_list_size) {
        em->max_error_list_size *= 2;
        Error **new_error_list = realloc(em->error_list, sizeof(Error*) * em->max_error_list_size);
        if (!new_error_list) {
            // Do not expect this...
            error_show(em);
            exit(1);
        }
        em->error_list = new_error_list;
    }
    em->error_list[em->error_list_size] = new_error;
    em->error_list_size ++;

    if (new_error->level == ERROR_LEVEL_FATAL) {
        error_show(em);
        exit(1);
    }
}

void error_show(ErrorManager *em) {
    size_t error_level_list_size = sizeof(error_level_list) / sizeof(error_level_list[0]);

    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->file_name) {
            fprintf(stderr, "%s:", error->file_name);
            if (error->line && error->col) {
                fprintf(stderr, "%zu:%zu:", error->line, error->col);
            }
            putc(' ', stderr);
        }

        const char *error_level_msg = {0};
        for (size_t j = 0; j < error_level_list_size; j ++) {
            if (error->level == error_level_list[j].type) {
                error_level_msg = error_level_list[j].msg;
                break;
            }
        }
        if (!error_level_msg) {
            error_level_msg = "INFO";
        }
        fprintf(stderr, "[%s] %s\n", error_level_msg, error->msg);

        if (error->raw_line) {
            fputc('\n', stderr);
            size_t line_digit = num_places(error->line);
            size_t format_digit = max(line_digit, 5);
            size_t space_digit = 0;
            if (error->col > 0) {
                space_digit = error->col - 1;
            }
            size_t grave_digit = 0;
            if (error->len > 0) {
                grave_digit = error->len - 1;
            }
            fprintf(stderr, "%*zu | %s\n", 
                (int) format_digit, error->line,
                error->raw_line);
            fprintf(stderr, "%*s | %*s^\n", 
                (int) format_digit, "", 
                (int) space_digit,  "");
            
            // Could not think of a better way to do so
            while (grave_digit != 0) {
                fputc('~', stderr);
                grave_digit --;
            }
        }
    }
}

bool error_has_type(ErrorManager *em, EnumError type) {
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->type == type) {
            return true;
        }
    }
    return false;
}

size_t error_count_type(ErrorManager *em, EnumError type) {
    size_t result = 0;
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->type == type) {
            result ++;
        }
    }
    return result;
}

bool error_has_level(ErrorManager *em, EnumErrorLevel level) {
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->level == level) {
            return true;
        }
    }
    return false;
}

size_t error_count_level(ErrorManager *em, EnumErrorLevel level) {
    size_t result = 0;
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->level == level) {
            result ++;
        }
    }
    return result;
}

bool error_has_level_higher_or_equal_than(ErrorManager *em, EnumErrorLevel level) {
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->level >= level) {
            return true;
        }
    }
    return false;
}

size_t error_count_level_higher_or_equal_than(ErrorManager *em, EnumErrorLevel level) {
    size_t result = 0;
    for (size_t i = 0; i < em->error_list_size; i ++) {
        Error *error = em->error_list[i];
        if (error->level >= level) {
            result ++;
        }
    }
    return result;
}

void error_manager_free(ErrorManager *em) {
    for (size_t i = 0; i < em->error_list_size; i ++) {
        free(em->error_list[i]);
    }
    free(em->error_list);
    free(em);
}