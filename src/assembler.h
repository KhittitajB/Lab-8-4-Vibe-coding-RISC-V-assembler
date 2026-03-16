#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdint.h>

#define MAX_OUTPUT 1024

typedef struct {
    uint32_t words[MAX_OUTPUT]; /* encoded 32-bit instruction words */
    int      count;             /* number of words produced          */
    int      error_line;        /* 0-based line index; -1 = no error */
    char     error_msg[128];    /* human-readable error description  */
} AssembleResult;

/* Two-pass RISC-V assembler.
 * lines      : array of source-line strings (not modified)
 * line_count : number of entries in lines[]
 * out        : filled on success; error_* filled on failure
 * Returns 0 on success, -1 on error. */
int assemble(const char **lines, int line_count, AssembleResult *out);

#endif /* ASSEMBLER_H */
