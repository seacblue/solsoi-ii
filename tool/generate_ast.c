#include <stdio.h>
#include <string.h>
#include <stdbool.h>

const char *file_name = "./program.txt";

#define FILE_LENGTH     256 << 10

void parse(const char *s) {
    bool first_letter = true;
    size_t s_len = strlen(s), format_len = 0;

    printf("    { %s, ", s);
    for (int i = s_len; i <= 24; i ++) {
        putc(' ', stdout);
    }
    putc('\"', stdout);
    for (int i = 4; i < s_len; i ++) {
        // AST_
        if (s[i] == '_') {
            first_letter = true;
            continue;
        }
        if (first_letter) {
            putc(s[i], stdout);
            format_len ++;
            first_letter = false;
        } else {
            putc(s[i] - ('A' - 'a'), stdout);
            format_len ++;
        }
    }
    putc('\"', stdout);
    for (int i = format_len; i <= 24; i ++) {
        putc(' ', stdout);
    }
    printf(" },\n");
}

int main(int argc, char *argv[]) {
    (void) argc;
    (void) argv;

    FILE *fp = fopen(file_name, "r");

    char buffer[FILE_LENGTH];
    char line[FILE_LENGTH];

    size_t length = fread(buffer, sizeof(char), sizeof(buffer) - sizeof(char), fp);
    buffer[length] = '\0';
    fclose(fp);
    
    size_t pos = 0;
    for (int i = 0; i < length; i ++) {
        if (buffer[i] != ',') {
            line[pos] = buffer[i];
            pos ++;
        } else {
            line[pos] = '\0';
            parse(line);
            pos = 0;
            i ++;
        }
    }

    return 0;
}