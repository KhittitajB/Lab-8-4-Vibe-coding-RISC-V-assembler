#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "assembler.h"
#include "parser.h"
#include "registers.h"
#include "symbols.h"
#include "instr_table.h"
#include "encode.h"

/* ------------------------------------------------------------------ */
/* Internal helpers                                                     */
/* ------------------------------------------------------------------ */

static void str_tolower(char *s) {
    for (; *s; s++)
        *s = (char)tolower((unsigned char)*s);
}

/* Copy src into buf, truncating at the first '#' (comment character). */
static void strip_comment(const char *src, char *buf, size_t bufsz) {
    size_t i = 0;
    while (src[i] && src[i] != '#' && i < bufsz - 1) {
        buf[i] = src[i];
        i++;
    }
    buf[i] = '\0';
}

/*
 * Split a comma-separated operand string into at most max_tok tokens.
 * Each token is whitespace-stripped.  Returns 0 on success, -1 on overflow.
 */
static int split_tokens(const char *ops, char tok[][MAX_OPERANDS],
                        int max_tok, int *n) {
    const char *p = ops;
    *n = 0;
    while (*p && *n < max_tok) {
        while (isspace((unsigned char)*p)) p++;
        if (!*p) break;
        const char *start = p;
        while (*p && *p != ',') p++;
        const char *end = p;
        while (end > start && isspace((unsigned char)*(end - 1))) end--;
        size_t len = (size_t)(end - start);
        if (len >= (size_t)MAX_OPERANDS) return -1;
        memcpy(tok[*n], start, len);
        tok[*n][len] = '\0';
        (*n)++;
        if (*p == ',') p++;
    }
    return 0;
}

/* Parse a decimal or 0x-hex integer literal. */
static int parse_imm_str(const char *s, int32_t *out) {
    char *end;
    if (!s || !*s) return -1;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        *out = (int32_t)strtoul(s, &end, 16);
    else
        *out = (int32_t)strtol(s, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    return (*end == '\0') ? 0 : -1;
}

/* Parse "imm(reg)" memory notation, e.g. "8(x2)" or "-4(x1)". */
static int parse_mem_operand(const char *s, int32_t *imm, int *reg) {
    const char *lp = strchr(s, '(');
    const char *rp = strchr(s, ')');
    if (!lp || !rp || rp < lp + 1) return -1;

    char buf[MAX_OPERANDS];
    size_t ilen = (size_t)(lp - s);
    if (ilen >= (size_t)MAX_OPERANDS) return -1;
    memcpy(buf, s, ilen);
    buf[ilen] = '\0';
    if (ilen == 0) { *imm = 0; }
    else if (parse_imm_str(buf, imm) < 0) return -1;

    size_t rlen = (size_t)(rp - lp - 1);
    if (rlen >= (size_t)MAX_OPERANDS) return -1;
    memcpy(buf, lp + 1, rlen);
    buf[rlen] = '\0';
    *reg = parse_register(buf);
    return (*reg >= 0) ? 0 : -1;
}

/* ------------------------------------------------------------------ */
/* Per-instruction encoder (called during Pass 2)                       */
/* ------------------------------------------------------------------ */

static int encode_instr(const char *mnemonic, const char *operands,
                        const SymbolTable *tbl, uint32_t pc,
                        uint32_t *word,
                        char *errbuf, size_t errsz) {
    char mn[MAX_MNEMONIC];
    strncpy(mn, mnemonic, MAX_MNEMONIC - 1);
    mn[MAX_MNEMONIC - 1] = '\0';
    str_tolower(mn);

    /* System instructions — fixed encoding, no operands */
    if (strcmp(mn, "ecall")  == 0) { *word = 0x00000073u; return 0; }
    if (strcmp(mn, "ebreak") == 0) { *word = 0x00100073u; return 0; }

    const InstrEntry *e = instr_lookup(mn);
    if (!e) {
        snprintf(errbuf, errsz, "unknown mnemonic '%s'", mnemonic);
        return -1;
    }

    char tok[4][MAX_OPERANDS];
    int  n = 0;
    if (split_tokens(operands, tok, 4, &n) < 0) {
        snprintf(errbuf, errsz, "operand parse error for '%s'", mnemonic);
        return -1;
    }

    int     rd = 0, rs1 = 0, rs2 = 0;
    int32_t imm = 0;

    switch (e->fmt) {

        /* ----------------------------------------------------------
         * R-type:  rd, rs1, rs2
         * ---------------------------------------------------------- */
        case FMT_R:
            if (n != 3) goto err_ops;
            if ((rd  = parse_register(tok[0])) < 0) goto err_reg;
            if ((rs1 = parse_register(tok[1])) < 0) goto err_reg;
            if ((rs2 = parse_register(tok[2])) < 0) goto err_reg;
            *word = encode_r(e->opcode, (uint8_t)rd,  e->funct3,
                             (uint8_t)rs1, (uint8_t)rs2, e->funct7);
            return 0;

        /* ----------------------------------------------------------
         * I-type: three sub-cases
         *   Load  (opcode 0x03):         rd, imm(rs1)
         *   Shift (opcode 0x13, f3 1/5): rd, rs1, shamt
         *   Arith / jalr (all others):   rd, rs1, imm
         * ---------------------------------------------------------- */
        case FMT_I:
            if (e->opcode == 0x03) {
                if (n != 2) goto err_ops;
                if ((rd = parse_register(tok[0])) < 0) goto err_reg;
                if (parse_mem_operand(tok[1], &imm, &rs1) < 0) goto err_mem;
            } else if (e->opcode == 0x13 &&
                       (e->funct3 == 0x1 || e->funct3 == 0x5)) {
                /* Shift: pack funct7 into upper imm bits */
                if (n != 3) goto err_ops;
                if ((rd  = parse_register(tok[0])) < 0) goto err_reg;
                if ((rs1 = parse_register(tok[1])) < 0) goto err_reg;
                if (parse_imm_str(tok[2], &imm) < 0) goto err_imm;
                imm = ((int32_t)e->funct7 << 5) | (imm & 0x1F);
            } else {
                if (n != 3) goto err_ops;
                if ((rd  = parse_register(tok[0])) < 0) goto err_reg;
                if ((rs1 = parse_register(tok[1])) < 0) goto err_reg;
                if (parse_imm_str(tok[2], &imm) < 0) goto err_imm;
            }
            *word = encode_i(e->opcode, (uint8_t)rd, e->funct3,
                             (uint8_t)rs1, imm);
            return 0;

        /* ----------------------------------------------------------
         * S-type:  rs2, imm(rs1)
         * ---------------------------------------------------------- */
        case FMT_S:
            if (n != 2) goto err_ops;
            if ((rs2 = parse_register(tok[0])) < 0) goto err_reg;
            if (parse_mem_operand(tok[1], &imm, &rs1) < 0) goto err_mem;
            *word = encode_s(e->opcode, e->funct3,
                             (uint8_t)rs1, (uint8_t)rs2, imm);
            return 0;

        /* ----------------------------------------------------------
         * B-type:  rs1, rs2, label_or_imm   (PC-relative)
         * ---------------------------------------------------------- */
        case FMT_B: {
            if (n != 3) goto err_ops;
            if ((rs1 = parse_register(tok[0])) < 0) goto err_reg;
            if ((rs2 = parse_register(tok[1])) < 0) goto err_reg;
            if (parse_imm_str(tok[2], &imm) < 0) {
                const Symbol *sym = symbols_find(tbl, tok[2]);
                if (!sym) {
                    snprintf(errbuf, errsz, "undefined symbol '%s'", tok[2]);
                    return -1;
                }
                imm = (int32_t)sym->address - (int32_t)pc;
            }
            *word = encode_b(e->opcode, e->funct3,
                             (uint8_t)rs1, (uint8_t)rs2, imm);
            return 0;
        }

        /* ----------------------------------------------------------
         * U-type:  rd, upper20_imm
         * The user supplies the 20-bit upper field; we shift it into
         * bits [31:12] before calling encode_u.
         * ---------------------------------------------------------- */
        case FMT_U:
            if (n != 2) goto err_ops;
            if ((rd = parse_register(tok[0])) < 0) goto err_reg;
            if (parse_imm_str(tok[1], &imm) < 0) goto err_imm;
            *word = encode_u(e->opcode, (uint8_t)rd,
                             (int32_t)((uint32_t)imm << 12));
            return 0;

        /* ----------------------------------------------------------
         * J-type:  rd, label_or_imm   (PC-relative)
         * ---------------------------------------------------------- */
        case FMT_J: {
            if (n != 2) goto err_ops;
            if ((rd = parse_register(tok[0])) < 0) goto err_reg;
            if (parse_imm_str(tok[1], &imm) < 0) {
                const Symbol *sym = symbols_find(tbl, tok[1]);
                if (!sym) {
                    snprintf(errbuf, errsz, "undefined symbol '%s'", tok[1]);
                    return -1;
                }
                imm = (int32_t)sym->address - (int32_t)pc;
            }
            *word = encode_j(e->opcode, (uint8_t)rd, imm);
            return 0;
        }

        default:
            snprintf(errbuf, errsz, "unsupported format for '%s'", mnemonic);
            return -1;
    }

err_ops:
    snprintf(errbuf, errsz, "wrong number of operands for '%s'", mnemonic);
    return -1;
err_reg:
    snprintf(errbuf, errsz, "invalid register in operands for '%s'", mnemonic);
    return -1;
err_mem:
    snprintf(errbuf, errsz, "invalid memory operand for '%s'", mnemonic);
    return -1;
err_imm:
    snprintf(errbuf, errsz, "invalid immediate for '%s'", mnemonic);
    return -1;
}

/* ------------------------------------------------------------------ */
/* Two-pass assembler                                                   */
/* ------------------------------------------------------------------ */

int assemble(const char **lines, int line_count, AssembleResult *out) {
    SymbolTable tbl;
    ParsedLine  pl;
    uint32_t    pc;
    int         i;
    char        linebuf[512];

    if (!lines || !out) return -1;

    memset(out, 0, sizeof(*out));
    out->error_line = -1;
    symbols_init(&tbl);

    /* ---- Pass 1: collect label → address mappings ---- */
    pc = 0;
    for (i = 0; i < line_count; i++) {
        strip_comment(lines[i], linebuf, sizeof(linebuf));
        if (parse_line(linebuf, &pl) < 0) continue; /* blank / comment */
        if (pl.label[0] != '\0') {
            if (symbols_add(&tbl, pl.label, pc) < 0) {
                out->error_line = i;
                snprintf(out->error_msg, sizeof(out->error_msg),
                         "duplicate or invalid label '%s'", pl.label);
                return -1;
            }
        }
        if (pl.mnemonic[0] != '\0') {
            if (out->count + (int)(pc / 4) >= MAX_OUTPUT) {
                out->error_line = i;
                snprintf(out->error_msg, sizeof(out->error_msg),
                         "program exceeds MAX_OUTPUT (%d) instructions",
                         MAX_OUTPUT);
                return -1;
            }
            pc += 4;
        }
    }

    /* ---- Pass 2: encode instructions ---- */
    pc          = 0;
    out->count  = 0;
    for (i = 0; i < line_count; i++) {
        strip_comment(lines[i], linebuf, sizeof(linebuf));
        if (parse_line(linebuf, &pl) < 0) continue;
        if (pl.mnemonic[0] == '\0')        continue;

        uint32_t word = 0;
        if (encode_instr(pl.mnemonic, pl.operands, &tbl, pc,
                         &word, out->error_msg,
                         sizeof(out->error_msg)) < 0) {
            out->error_line = i;
            return -1;
        }
        out->words[out->count++] = word;
        pc += 4;
    }
    return 0;
}
