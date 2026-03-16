#include <assert.h>
#include <stddef.h>
#include "symbols.h"

int main(void) {
    SymbolTable tbl;
    const Symbol *s;

    symbols_init(&tbl);
    assert(tbl.count == 0);

    /* --- basic add and find --- */
    assert(symbols_add(&tbl, "main", 0x0000) == 0);
    assert(symbols_add(&tbl, "loop", 0x0004) == 0);
    assert(symbols_add(&tbl, "end",  0x0008) == 0);
    assert(tbl.count == 3);

    s = symbols_find(&tbl, "main");
    assert(s != NULL);
    assert(s->address == 0x0000);

    s = symbols_find(&tbl, "loop");
    assert(s != NULL);
    assert(s->address == 0x0004);

    s = symbols_find(&tbl, "end");
    assert(s != NULL);
    assert(s->address == 0x0008);

    /* --- not found --- */
    assert(symbols_find(&tbl, "start") == NULL);
    assert(symbols_find(&tbl, "")      == NULL);
    assert(symbols_find(&tbl, NULL)    == NULL);
    assert(symbols_find(NULL,  "main") == NULL);

    /* --- duplicate label rejected --- */
    assert(symbols_add(&tbl, "loop", 0x0010) == -1);
    assert(tbl.count == 3); /* unchanged */

    /* --- invalid inputs rejected --- */
    assert(symbols_add(&tbl, NULL, 0x0000) == -1);
    assert(symbols_add(&tbl, "",   0x0000) == -1);
    assert(symbols_add(NULL, "x",  0x0000) == -1);

    /* --- address 0 is a valid address --- */
    assert(symbols_add(&tbl, "zero_addr", 0x0000) == 0);
    s = symbols_find(&tbl, "zero_addr");
    assert(s != NULL);
    assert(s->address == 0x0000);

    /* --- multiple symbols, verify no cross-contamination --- */
    assert(symbols_add(&tbl, "a", 0x1000) == 0);
    assert(symbols_add(&tbl, "b", 0x2000) == 0);
    assert(symbols_find(&tbl, "a")->address == 0x1000);
    assert(symbols_find(&tbl, "b")->address == 0x2000);

    return 0;
}
