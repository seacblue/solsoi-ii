#include "./lexer.h"
#include "./error.h"

#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define __DEBUG

const TokenPair token_kw[] = {
    { TOKEN_KW_IF,          "if"        },
    { TOKEN_KW_ELSE,        "else"      },
    { TOKEN_KW_WHILE,       "while"     },
    { TOKEN_KW_BREAK,       "break"     },
    { TOKEN_KW_CONTINUE,    "continue"  },
    { TOKEN_KW_RETURN,      "return"    },
    { TOKEN_KW_INT,         "int"       },
    { TOKEN_KW_FLOAT,       "float"     },
    { TOKEN_KW_STRING,      "string"    },
    { TOKEN_KW_VOID,        "void"      },
};

const TokenPair token_op[] = {
    // Length of 2
    { TOKEN_GTE,                        ">="    },
    { TOKEN_LTE,                        "<="    },
    { TOKEN_EQ,                         "=="    },
    { TOKEN_NEQ,                        "!="    },
    { TOKEN_SINGLE_LINE_COMMENT,        "//"    },
    // Length of 1
    { TOKEN_ASSIGN,                     "="     },
    { TOKEN_PLUS,                       "+"     },
    { TOKEN_MINUS,                      "-"     },
    { TOKEN_STAR,                       "*"     },
    { TOKEN_SLASH,                      "/"     },
    { TOKEN_PERCENT,                    "%%"    },
    { TOKEN_GT,                         ">"     },
    { TOKEN_LT,                         "<"     },
    { TOKEN_LPAREN,                     "("     },
    { TOKEN_RPAREN,                     ")"     },
    { TOKEN_LBRACE,                     "{"     },
    { TOKEN_RBRACE,                     "}"     },
    { TOKEN_LBRACKET,                   "["     },
    { TOKEN_RBRACKET,                   "]"     },
    { TOKEN_DOT,                        "."     },
    { TOKEN_COMMA,                      ","     },
};

#define DEFAULT_MAX_TOKEN               128
#define MAX_UNEXPECTED_TOKEN_ERROR      5

#define is_empty(c) \
    ((c) == ' ' || (c) == '\r' || (c) == '\n' || (c) == '\t')
#define is_new_line(c) \
    ((c) == '\n')

#define lexer_forward(lx) \
    ((lx)->scan ++); \
    ((lx)->col ++)
#define lexer_forward_sized(lx, sz) \
    ((lx)->scan += (sz)); \
    ((lx)->col += (sz))
#define lexer_new_line(lx) \
    ((lx)->scan ++); \
    ((lx)->line ++); \
    ((lx)->col = 1); \
    ((lx)->line_start = (lx)->scan)

static void lexer_trim(Lexer *lx);
static void lexer_consume_to_end_line(Lexer *lx);
static const char* lexer_get_line(Lexer *lx);
static void lexer_next_token(Lexer *lx, Token *tok);
static const char* lexer_seek_ident(Lexer *lx);
static const char* lexer_seek_number(Lexer *lx);

void lexer_run(ContextManager *ctx, Lexer *lx, const char *file_name, const char *file) {
    lx->ctx = ctx;

    lx->file_name = file_name;
    lx->file = file;
    lx->scan = (char*) file;
    lx->line_start = lx->scan;

    lx->line = 1;
    lx->col = 1;

    lx->tok_list_size = 0;
    lx->max_tok_list_size = DEFAULT_MAX_TOKEN;
    lx->tok_list = malloc(sizeof(Token*) * lx->max_tok_list_size);

    if (!lx->tok_list) {
        error(lx->ctx->em, ERROR_LEXER_MALLOC, lx->file_name, NULL, 0, 0, 0, (size_t) DEFAULT_MAX_TOKEN);
    }

#ifdef __DEBUG
    printf("[DEBUG] [lexer_run] got file, size = %zu\n", strlen(lx->file));
#endif

    // Will implement next: actual lexer behaviour
    // first eof, next op, next kw, finally some dynamic length stuff
    
    while (true) {
        Token* next_token = malloc(sizeof(Token));
        next_token->type = TOKEN_EMPTY;
        lexer_next_token(lx, next_token);
        if (next_token->type == TOKEN_EMPTY) {
            // It might catch a comment
            continue;
        }
        
        if (lx->tok_list_size == lx->max_tok_list_size) {
            lx->max_tok_list_size *= 2;
            Token **new_tok_list = realloc(lx->tok_list, sizeof(Token*) * lx->max_tok_list_size);
            if (!new_tok_list) {
                error(lx->ctx->em, ERROR_LEXER_REALLOC, lx->file_name, NULL, 0, 0, 0, lx->max_tok_list_size);
            }
            lx->tok_list = new_tok_list;
        }
        lx->tok_list[lx->tok_list_size] = next_token;
        lx->tok_list_size ++;

        if (next_token->type == TOKEN_EOF) {
            break;
        }
    }

    error_show(ctx->em);
    if (error_has_level_higher_or_equal_than(ctx->em, ERROR_LEVEL_ERROR)) {
        exit(1);
    }
}

void lexer_trim(Lexer *lx) {
    while (*(lx->scan) != '\0' && is_empty(*(lx->scan))) {
        if (is_new_line(*(lx->scan))) {
            lexer_new_line(lx);
        } else {
            lexer_forward(lx);
        }
    }
}

void lexer_consume_to_end_line(Lexer *lx) {
    while (*(lx->scan) != '\0' && !is_new_line(*(lx->scan))) {
        lexer_forward(lx);
    }
    if (*(lx->scan) != '\0') {
        lexer_new_line(lx);
    }
}

const char* lexer_get_line(Lexer *lx) {
    const char *seek_ptr = lx->line_start;
    while (*seek_ptr != '\0' && *seek_ptr != '\n') {
        seek_ptr ++;
    }
    size_t len = (size_t) (seek_ptr - lx->line_start);
    char *line = malloc(len + 1);
    memcpy(line, lx->line_start, len);
    line[len] = '\0';
    return line;
}

void lexer_next_token(Lexer *lx, Token *tok) {
    lexer_trim(lx);

    if (*(lx->scan) == '\0') {
        *tok = (Token) {
            .type = TOKEN_EOF,
            .line = lx->line,
            .col = lx->col,
            .len = 1,
            .value = ""
        };
        return;
    }

    size_t free_space = strlen(lx->file) - (long long unsigned) lx->scan + (long long unsigned) lx->file;
    size_t op_size = sizeof(token_op) / sizeof(token_op[0]);
    for (int i = 0; i < op_size; i ++) {
        const char* token_op_kw = token_op[i].kw;
        size_t token_op_kw_size = strlen(token_op_kw);
        if (free_space < token_op_kw_size) {
            continue;
        }
        if (!memcmp(lx->scan, token_op_kw, token_op_kw_size)) {
            if (token_op[i].type == TOKEN_SINGLE_LINE_COMMENT) {
                lexer_consume_to_end_line(lx);
                return;
            }
            *tok = (Token) {
                .type = token_op[i].type,
                .line = lx->line,
                .col = lx->col,
                .len = token_op_kw_size,
                .value = ""
            };
            lexer_forward_sized(lx, token_op_kw_size);
            return;
        }

    }

    size_t kw_size = sizeof(token_kw) / sizeof(token_kw[0]);
    for (int i = 0; i < kw_size; i ++) {
        const char* token_kw_kw = token_kw[i].kw;
        size_t token_kw_kw_size = strlen(token_kw_kw);
        if (free_space < token_kw_kw_size) {
            continue;
        }
        if (!memcmp(lx->scan, token_kw_kw, token_kw_kw_size)) {
            *tok = (Token) {
                .type = token_kw[i].type,
                .line = lx->line,
                .col = lx->col,
                .len = token_kw_kw_size,
                .value = ""
            };
            lexer_forward_sized(lx, token_kw_kw_size);
            return;
        }
    }

    if (isalpha(*(lx->scan)) || *(lx->scan) == '_') {
        const char *ident_val = lexer_seek_ident(lx);
        size_t ident_val_size = strlen(ident_val);
        *tok = (Token) {
            .type = TOKEN_IDENT,
            .line = lx->line,
            .col = lx->col,
            .len = ident_val_size,
            .value = ident_val
        };
        lexer_forward_sized(lx, ident_val_size);
        return;
    }

    if (isdigit(*(lx->scan))) {
        const char *number_val = lexer_seek_number(lx);
        size_t number_val_size = strlen(number_val);
        *tok = (Token) {
            .type = TOKEN_IDENT,
            .line = lx->line,
            .col = lx->col,
            .len = number_val_size,
            .value = number_val
        };
        lexer_forward_sized(lx, number_val_size);
        return;
    }

    // Unexpected token
    *tok = (Token) {
        .type = TOKEN_ERROR,
        .line = lx->line,
        .col = lx->col,
        .len = 1,
        .value = ""
    };

    if (error_count_type(lx->ctx->em, ERROR_LEXER_UNEXPECTED_TOKEN) < MAX_UNEXPECTED_TOKEN_ERROR) {
        const char *raw_line = lexer_get_line(lx);
        char tok[2] = { *(lx->scan) };
        error(lx->ctx->em, ERROR_LEXER_UNEXPECTED_TOKEN, lx->file_name, raw_line, lx->line, lx->col, 1, tok);
    }

    lexer_forward(lx);
}

const char* lexer_seek_ident(Lexer *lx) {
    const char *seek_ptr = lx->scan;
    while (*seek_ptr != '\0' && (
        isalpha(*seek_ptr) || *seek_ptr == '_' || isdigit(*seek_ptr))) {
        seek_ptr ++;
    }
    size_t len = (size_t) (seek_ptr - lx->scan);
    char *ident_val = malloc(len + 1);
    memcpy(ident_val, lx->scan, len);
    ident_val[len] = '\0';
    return ident_val;
}

const char* lexer_seek_number(Lexer *lx) {
    const char *seek_ptr = lx->scan;
    while (*seek_ptr != '\0' && isdigit(*seek_ptr)) {
        seek_ptr ++;
    }
    size_t len = (size_t) (seek_ptr - lx->scan);
    char *number_val = malloc(len + 1);
    memcpy(number_val, lx->scan, len);
    number_val[len] = '\0';
    return number_val;
}

void token_print(Token *tok) {
    const char *msg = {0};
    bool show_value = false;

    if (tok->type == TOKEN_EMPTY) {
        msg = "EMPTY";
    }
    if (tok->type == TOKEN_EOF) {
        msg = "EOF";
    }
    if (tok->type == TOKEN_IDENT) {
        msg = "IDENT";
        show_value = true;
    }
    if (tok->type == TOKEN_NUMBER) {
        msg = "NUMBER";
        show_value = true;
    }

    if (!msg) {
        size_t kw_size = sizeof(token_kw) / sizeof(token_kw[0]);
        for (int i = 0; i < kw_size; i ++) {
            if (tok->type == token_kw[i].type) {
                msg = token_kw[i].kw;
                break;
            }
        }
    }

    if (!msg) {
        size_t op_size = sizeof(token_op) / sizeof(token_op[0]);
        for (int i = 0; i < op_size; i ++) {
            if (tok->type == token_op[i].type) {
                msg = token_op[i].kw;
                break;
            }
        }
    }
    
    if (tok->type == TOKEN_ERROR || !msg) {
        msg = "ERROR";
    }

    if (show_value) {
        printf("[%d, %d] %s (%s)", tok->line, tok->col, msg, tok->value);
    } else {
        printf("[%d, %d] %s", tok->line, tok->col, msg);
    }
}

void token_print_list(Token **tok_list, int tok_list_size) {
    for (int i = 0; i < tok_list_size; i ++) {
        token_print(tok_list[i]);
        printf("\n");
    }
}

void lexer_free(Lexer *lx) {
    for (int i = 0; i < lx->tok_list_size; i ++) {
        free(lx->tok_list[i]);
    }
    free(lx);
}