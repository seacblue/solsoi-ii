#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

#include "./lexer.h"

const char *filename = "./program.txt";

#define FILE_LENGTH     4 << 10
#define WORD_COUNT      256

bool isEmpty(char c) {
    return c == ' ' || c == '\r' || c == '\n' || c == '\t';
}

// TODO: a tokenizer

int main(int argc, char *argv[]) {
    (void) argc;
    (void) argv;
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("[WARN] cannot open this file");
        return 1;
    }

    char buffer[FILE_LENGTH];

    size_t length = fread(buffer, sizeof(char), sizeof(buffer) - sizeof(char), fp);
    buffer[length] = '\0';
    fclose(fp);
    
    Lexer lx;
    lexer_run(&lx, buffer);

    Token first_tok = {
        .type   = TOKEN_IDENT,
        .line   = 1,
        .col    = 1,
        .len    = 4,
        .value  = "test"
    };
    Token second_tok = {
        .type   = TOKEN_GTE,
        .line   = 1,
        .col    = 6,
        .len    = 1
    };
    Token *tok[] = {&first_tok, &second_tok};

    token_print_list(tok, sizeof(tok) / sizeof(tok[0]));

    return 0;
}