#include <assert.h>
#include <string.h>
#include "parser.h"

int main(void) {
    ParsedLine pl;

    /* --- mnemonic only --- */
    assert(parse_line("NOP", &pl) == 0);
    assert(strcmp(pl.label,    "")    == 0);
    assert(strcmp(pl.mnemonic, "NOP") == 0);
    assert(strcmp(pl.operands, "")    == 0);

    /* --- mnemonic + operands --- */
    assert(parse_line("ADD x1, x2, x3", &pl) == 0);
    assert(strcmp(pl.label,    "")              == 0);
    assert(strcmp(pl.mnemonic, "ADD")           == 0);
    assert(strcmp(pl.operands, "x1, x2, x3")   == 0);

    /* --- label + mnemonic --- */
    assert(parse_line("start: NOP", &pl) == 0);
    assert(strcmp(pl.label,    "start") == 0);
    assert(strcmp(pl.mnemonic, "NOP")   == 0);
    assert(strcmp(pl.operands, "")      == 0);

    /* --- label + mnemonic + operands --- */
    assert(parse_line("loop: ADD x1, x2, x3", &pl) == 0);
    assert(strcmp(pl.label,    "loop")          == 0);
    assert(strcmp(pl.mnemonic, "ADD")           == 0);
    assert(strcmp(pl.operands, "x1, x2, x3")   == 0);

    /* --- leading whitespace is ignored --- */
    assert(parse_line("   SUB x5, x6", &pl) == 0);
    assert(strcmp(pl.label,    "")           == 0);
    assert(strcmp(pl.mnemonic, "SUB")        == 0);
    assert(strcmp(pl.operands, "x5, x6")    == 0);

    /* --- trailing whitespace in operands is trimmed --- */
    assert(parse_line("MV x1, x2   ", &pl) == 0);
    assert(strcmp(pl.operands, "x1, x2")   == 0);

    /* --- invalid: NULL line --- */
    assert(parse_line(NULL, &pl) == -1);

    /* --- invalid: NULL out --- */
    assert(parse_line("ADD x1, x2", NULL) == -1);

    /* --- invalid: empty string --- */
    assert(parse_line("", &pl) == -1);

    /* --- invalid: whitespace only --- */
    assert(parse_line("   ", &pl) == -1);

    /* --- invalid: label with no mnemonic --- */
    assert(parse_line("loop:", &pl) == -1);

    return 0;
}
