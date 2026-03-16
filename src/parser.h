#ifndef PARSER_H
#define PARSER_H

#define MAX_LABEL    64
#define MAX_MNEMONIC 64
#define MAX_OPERANDS 128

typedef struct {
    char label[MAX_LABEL];       /* empty string if no label */
    char mnemonic[MAX_MNEMONIC]; /* instruction mnemonic */
    char operands[MAX_OPERANDS]; /* raw operand string, empty if none */
} ParsedLine;

/* Parse one line of assembly into out.
 * Returns 0 on success, -1 on invalid or empty input. */
int parse_line(const char *line, ParsedLine *out);

#endif /* PARSER_H */
