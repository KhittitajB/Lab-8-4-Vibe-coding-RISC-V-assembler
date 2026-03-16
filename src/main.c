#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"

#define MAX_LINES     1024
#define MAX_LINE_LEN  256

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source.s>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        fprintf(stderr, "Error: cannot open '%s'\n", argv[1]);
        return 1;
    }

    /* Read all lines into a buffer */
    char   storage[MAX_LINES][MAX_LINE_LEN];
    const char *lines[MAX_LINES];
    int    count = 0;

    while (count < MAX_LINES &&
           fgets(storage[count], MAX_LINE_LEN, fp)) {
        /* Strip trailing newline */
        size_t len = strlen(storage[count]);
        if (len > 0 && storage[count][len - 1] == '\n')
            storage[count][len - 1] = '\0';
        lines[count] = storage[count];
        count++;
    }
    fclose(fp);

    /* Assemble */
    AssembleResult result;
    if (assemble(lines, count, &result) < 0) {
        fprintf(stderr, "Error on line %d: %s\n",
                result.error_line + 1, result.error_msg);
        return 1;
    }

    /* Print hex output — one 32-bit word per line */
    printf("Assembled %d instruction(s):\n", result.count);
    for (int i = 0; i < result.count; i++)
        printf("  [%3d]  0x%08X\n", i, result.words[i]);

    return 0;
}
