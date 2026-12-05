#include <stdio.h>

#include "./context.h"
#include "./lexer.h"
#include "./parser.h"

const char *file_name = "./program.txt";

#define FILE_LENGTH     4 << 10

int main(int argc, char *argv[]) {
    (void) argc;
    (void) argv;
    
    ContextManager compiler_context;
    context_manager_init(&compiler_context);

    FILE *fp = fopen(file_name, "r");
    if (!fp) {
        error(compiler_context.em, ERROR_FILE_OPEN, file_name, NULL, 0, 0, 0, file_name);
    }

    char buffer[FILE_LENGTH];

    size_t length = fread(buffer, sizeof(char), sizeof(buffer) - sizeof(char), fp);
    buffer[length] = '\0';
    fclose(fp);
    
    Lexer lx;
    lexer_run(&compiler_context, &lx, file_name, buffer);
    token_print_list(lx.tok_list, lx.tok_list_size);
    
    Parser ps;
    parser_run(&compiler_context, &ps, file_name, lx.tok_list, lx.tok_list_size);

    lexer_free(&lx);
    parser_free(&ps);
    context_manager_free(&compiler_context);

    return 0;
}