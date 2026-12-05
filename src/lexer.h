#ifndef LEXER_H_
#define LEXER_H_

#include <stdlib.h>
#include <stdbool.h>

#include "./context.h"

typedef enum {
    TOKEN_EMPTY,

    TOKEN_EOF,                  // EOF
    TOKEN_IDENT,                // hello
    TOKEN_NUMBER,               // 123
    
    TOKEN_KW_IF,
    TOKEN_KW_ELSE,
    TOKEN_KW_WHILE,
    TOKEN_KW_BREAK,
    TOKEN_KW_CONTINUE,
    TOKEN_KW_RETURN,
    TOKEN_KW_INT,
    TOKEN_KW_FLOAT,
    TOKEN_KW_STRING,
    TOKEN_KW_VOID,
    
    TOKEN_ASSIGN,               // =
    TOKEN_PLUS,                 // +
    TOKEN_MINUS,                // -
    TOKEN_STAR,                 // *
    TOKEN_SLASH,                // /
    TOKEN_PERCENT,              // %
    TOKEN_GT,                   // >
    TOKEN_LT,                   // <
    TOKEN_GTE,                  // >=
    TOKEN_LTE,                  // <=
    TOKEN_EQ,                   // ==
    TOKEN_NEQ,                  // !=
    TOKEN_LPAREN,               // (
    TOKEN_RPAREN,               // )
    TOKEN_LBRACE,               // {
    TOKEN_RBRACE,               // }
    TOKEN_LBRACKET,             // [
    TOKEN_RBRACKET,             // ]
    TOKEN_DOT,                  // .
    TOKEN_COMMA,                // ,
    TOKEN_SINGLE_LINE_COMMENT,  // //

    TOKEN_ERROR
} EnumToken;

typedef struct {
    EnumToken type;
    const char *kw;
} TokenPair;

typedef struct {
    EnumToken type;
    int line, col;
    int len;

    const char *value;
} Token;

typedef struct {
    const ContextManager *ctx;

    const char *file_name;
    const char *file;
    char *scan;
    char *line_start;
    int line, col;

    Token **tok_list;
    size_t tok_list_size, max_tok_list_size;
} Lexer;

void lexer_run(ContextManager *ctx, Lexer *lx, const char *file_name, const char *file);

void token_print(Token *tok);
void token_print_list(Token **tok_list, int tok_list_size);

void lexer_free(Lexer *lx);

#endif // LEXER_H_