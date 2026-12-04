#include "./lexer.h"
#include "./error.h"

#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define __DEBUG

const TokenPair token_kw[] = {
    { TOKEN_KW_IF,      "if"    },
    { TOKEN_KW_ELSE,    "else"  },
    { TOKEN_KW_WHILE,   "while" },
};

const TokenPair token_op[] = {
    // Length of 2
    { TOKEN_GTE,        ">="    },
    { TOKEN_LTE,        "<="    },
    { TOKEN_EQ,         "=="    },
    { TOKEN_NEQ,        "!="    },
    // Length of 1
    { TOKEN_ASSIGN,     "="     },
    { TOKEN_PLUS,       "+"     },
    { TOKEN_MINUS,      "-"     },
    { TOKEN_STAR,       "*"     },
    { TOKEN_SLASH,      "/"     },
    { TOKEN_GT,         ">"     },
    { TOKEN_LT,         "<"     },
    { TOKEN_LPAREN,     "("     },
    { TOKEN_RPAREN,     ")"     },
    { TOKEN_LBRACE,     "{"     },
    { TOKEN_RBRACE,     "}"     },
    { TOKEN_LBRACKET,   "["     },
    { TOKEN_RBRACKET,   "]"     },
    { TOKEN_HASH,       "#"     },
    { TOKEN_DOT,        "."     },
};

#define DEFAULT_MAX_TOKEN   128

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
    ((lx)->col = 1)

static void lexer_trim(Lexer *lx);
static void lexer_consume_to_end_line(Lexer *lx);
static void lexer_next_token(Lexer *lx, Token *tok);
static const char* lexer_seek_ident(Lexer *lx);
static const char* lexer_seek_number(Lexer *lx);

void lexer_run(Lexer *lx, const char *file) {
    lx->file = file;
    lx->scan = (char*) file;

    lx->line = 1;
    lx->col = 1;

    lx->tok_size = 0;
    lx->max_tok_size = DEFAULT_MAX_TOKEN;
    lx->tok = malloc(sizeof(Token*) * lx->max_tok_size);

    if (!lx->tok) {
        error_throw(ERROR_LEXER_MALLOC, DEFAULT_MAX_TOKEN);
    }

#ifdef __DEBUG
    printf("[DEBUG] [lexer_run] got file, size = %llu\n", strlen(lx->file));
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
        // Dynamically expand this array
        if (lx->tok_size == lx->max_tok_size) {
            lx->max_tok_size *= 2;
            Token **new_tok = realloc(lx->tok, sizeof(Token*) * lx->max_tok_size);
            if (!new_tok) {
                error_throw(ERROR_LEXER_REALLOC, lx->max_tok_size);
            }
            lx->tok = new_tok;
        }
        lx->tok[lx->tok_size] = next_token;
        lx->tok_size ++;

        if (next_token->type == TOKEN_EOF) {
            break;
        }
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
            if (token_op[i].type == TOKEN_HASH) {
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

    // Default and should not run here
    // TODO: should be an lexer error
    *tok = (Token) {
        .type = TOKEN_ERROR,
        .line = lx->line,
        .col = lx->col,
        .len = 1,
        .value = ""
    };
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