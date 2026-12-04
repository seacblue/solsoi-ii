#include "./lexer.h"
#include "./error.h"

#include <assert.h>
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
};

#define DEFAULT_MAX_TOKEN   128

Token* lexer_next_token(Lexer *lx);

void lexer_run(Lexer *lx, const char *file) {
    lx->file = file;
    lx->file_size = (size_t) strlen(file);
    lx->scan = (char*) file;

    lx->line = 1;
    lx->col = 1;

    lx->tok_size = 0;
    lx->max_tok_size = DEFAULT_MAX_TOKEN;
    lx->tok = malloc(sizeof(Token**) * lx->max_tok_size);

    if (!lx->tok) {
        error_throw(ERROR_LEXER_MALLOC, DEFAULT_MAX_TOKEN);
    }

#ifdef __DEBUG
    printf("[DEBUG] [lexer_run] got file, size = %llu\n", lx->file_size);
#endif

    // Will implement next: actual lexer behaviour
    // first eof, next op, next kw, finally some dynamic length stuff
    
    while (true) {
        Token* next_token = lexer_next_token(lx);
        // Dynamically expand this array
        if (lx->tok_size == lx->max_tok_size) {
            lx->max_tok_size *= 2;
            Token **new_tok = realloc(lx->tok, sizeof(Token*) * lx->max_tok_size);
            if (!new_tok) {
                error_throw(ERROR_LEXER_REALLOC, lx->max_tok_size);
            }
            lx->tok = new_tok;
        }
        memcpy(lx->tok + lx->tok_size * sizeof(Token*), next_token, sizeof(Token*));
        lx->tok_size ++;

        if (next_token->type == TOKEN_EOF) {
            break;
        }
    }
}

Token* lexer_next_token(Lexer *lx) {
    // Token* next_token = 
    if (*(lx->scan) == '\0') {
        
    }
    assert(false && "not implemented yet");
}

void token_print(Token *tok) {
    const char *msg = {0};
    bool show_value = false;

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
    if (tok->type == TOKEN_STRING) {
        msg = "STRING";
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