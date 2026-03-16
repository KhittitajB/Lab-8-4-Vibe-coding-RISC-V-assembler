#include <string.h>
#include "symbols.h"

void symbols_init(SymbolTable *tbl) {
    if (!tbl)
        return;
    memset(tbl, 0, sizeof(*tbl));
}

int symbols_add(SymbolTable *tbl, const char *name, uint32_t address) {
    if (!tbl || !name || name[0] == '\0')
        return -1;
    if (strlen(name) >= MAX_SYM_NAME)
        return -1;
    if (tbl->count >= MAX_SYMBOLS)
        return -1;
    if (symbols_find(tbl, name) != NULL)
        return -1; /* duplicate */

    strncpy(tbl->entries[tbl->count].name, name, MAX_SYM_NAME - 1);
    tbl->entries[tbl->count].name[MAX_SYM_NAME - 1] = '\0';
    tbl->entries[tbl->count].address = address;
    tbl->count++;
    return 0;
}

const Symbol *symbols_find(const SymbolTable *tbl, const char *name) {
    int i;
    if (!tbl || !name || name[0] == '\0')
        return NULL;
    for (i = 0; i < tbl->count; i++) {
        if (strcmp(tbl->entries[i].name, name) == 0)
            return &tbl->entries[i];
    }
    return NULL;
}
