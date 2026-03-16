#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stdint.h>

#define MAX_SYMBOLS  256
#define MAX_SYM_NAME  64

typedef struct {
    char     name[MAX_SYM_NAME];
    uint32_t address;
} Symbol;

typedef struct {
    Symbol  entries[MAX_SYMBOLS];
    int     count;
} SymbolTable;

/* Initialise a SymbolTable (zero it out). */
void symbols_init(SymbolTable *tbl);

/* Add a symbol.
 * Returns  0 on success.
 * Returns -1 if name is NULL/empty, name is too long, table is full,
 *            or a duplicate name already exists. */
int symbols_add(SymbolTable *tbl, const char *name, uint32_t address);

/* Find a symbol by name.
 * Returns a pointer to the Symbol inside the table, or NULL if not found. */
const Symbol *symbols_find(const SymbolTable *tbl, const char *name);

#endif /* SYMBOLS_H */
