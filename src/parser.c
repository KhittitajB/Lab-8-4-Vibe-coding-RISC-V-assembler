#include <ctype.h>
#include <string.h>
#include "parser.h"

static const char *skip_ws(const char *s) {
    while (*s && isspace((unsigned char)*s))
        s++;
    return s;
}

int parse_line(const char *line, ParsedLine *out) {
    const char *p;
    const char *colon;
    const char *first_ws;
    const char *mn_start;
    const char *end;
    size_t len;

    if (!line || !out)
        return -1;

    memset(out, 0, sizeof(*out));

    p = skip_ws(line);
    if (*p == '\0')
        return -1;

    /* Detect a label: first token that ends with ':' */
    colon = strchr(p, ':');
    first_ws = p;
    while (*first_ws && !isspace((unsigned char)*first_ws))
        first_ws++;

    if (colon && colon < first_ws) {
        len = (size_t)(colon - p);
        if (len == 0 || len >= MAX_LABEL)
            return -1;
        memcpy(out->label, p, len);
        out->label[len] = '\0';
        p = skip_ws(colon + 1);
        if (*p == '\0')
            return -1; /* label with no mnemonic */
    }

    /* Read mnemonic */
    mn_start = p;
    while (*p && !isspace((unsigned char)*p))
        p++;
    len = (size_t)(p - mn_start);
    if (len == 0 || len >= MAX_MNEMONIC)
        return -1;
    memcpy(out->mnemonic, mn_start, len);
    out->mnemonic[len] = '\0';

    /* Read operands — rest of the line, whitespace-trimmed */
    p = skip_ws(p);
    if (*p != '\0') {
        end = p + strlen(p);
        while (end > p && isspace((unsigned char)*(end - 1)))
            end--;
        len = (size_t)(end - p);
        if (len >= MAX_OPERANDS)
            return -1;
        memcpy(out->operands, p, len);
        out->operands[len] = '\0';
    }

    return 0;
}
