#ifndef LEXER_H_
#define LEXER_H_

#include <stdlib.h>

typedef enum {
    TOKEN_EOF,                  // EOF
    TOKEN_IDENT,                // hello
    TOKEN_NUMBER,               // 123.45
    TOKEN_STRING,               // "hello"
    
    TOKEN_KW_IF,
    TOKEN_KW_ELSE,
    TOKEN_KW_WHILE,
    
    TOKEN_ASSIGN,               // =
    TOKEN_PLUS,                 // +
    TOKEN_MINUS,                // -
    TOKEN_STAR,                 // *
    TOKEN_SLASH,                // /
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

    char *value;
} Token;

typedef struct {
    const char *file;
    size_t file_size;
    char *scan;
    int line, col;

    Token **tok;
    size_t tok_size, max_tok_size;
} Lexer;

// Methods
void lexer_run(Lexer *lx, const char *file);

void token_print(Token *tok);
void token_print_list(Token **tok_list, int tok_list_size);

#endif // LEXER_H_