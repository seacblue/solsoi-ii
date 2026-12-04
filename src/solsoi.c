#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

#include "./error.h"
#include "./lexer.h"

const char *filename = "./program.txt";

#define FILE_LENGTH     4 << 10
#define WORD_COUNT      256

int main(int argc, char *argv[]) {
    (void) argc;
    (void) argv;
    
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        error_throw(ERROR_FILE_OPEN, filename);
    }

    char buffer[FILE_LENGTH];

    size_t length = fread(buffer, sizeof(char), sizeof(buffer) - sizeof(char), fp);
    buffer[length] = '\0';
    fclose(fp);
    
    Lexer lx;
    lexer_run(&lx, buffer);
    token_print_list(lx.tok, lx.tok_size);

    return 0;
}