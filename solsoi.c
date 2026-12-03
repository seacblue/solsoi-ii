#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

const char *filename = "./program.txt";

#define FILE_LENGTH     4 << 10
#define WORD_COUNT      256

bool isEmpty(char c) {
    return c == ' ' || c == '\r' || c == '\n' || c == '\t';
}

int main(int argc, char *argv[]) {
    (void) argc;
    (void) argv;
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("[WARN] cannot open this file");
        return 1;
    }

    char buffer[FILE_LENGTH];
    char *word[WORD_COUNT];

    size_t length = fread(buffer, sizeof(char), sizeof(buffer) - sizeof(char), fp);
    buffer[length] = '\0';
    fclose(fp);

    int wordCount   = 0;
    char *scan      = buffer;

    while (*scan != '\0') {
        while (isEmpty(*scan)) {
            scan ++;
        }
        if (*scan == '\0') {
            break;
        }
        if (wordCount == WORD_COUNT) {
            // Reached word count limit
            break;
        }

        // Add a word
        word[wordCount] = scan;
        wordCount ++;

        while (*scan != '\0' && !isEmpty(*scan)) {
            scan ++;
        }
        if (*scan != '\0') {
            // Make the pointer a word divider
            *scan = '\0';
            scan ++;
        }
    }

    printf("[INFO] got %d word(s)\n", wordCount);

    for (int i = 0; i < wordCount; i ++) {
        printf("[WORD %d] %s\n", i, word[i]);
    }

    return 0;
}