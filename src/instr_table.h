#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>
#include <stddef.h>

/* Instruction encoding formats (RV32I) */
typedef enum {
    FMT_R,   /* rd, rs1, rs2          — opcode + funct3 + funct7     */
    FMT_I,   /* rd, rs1, imm12        — opcode + funct3               */
    FMT_S,   /* rs1, rs2, imm12       — opcode + funct3               */
    FMT_B,   /* rs1, rs2, imm13(PC)   — opcode + funct3               */
    FMT_U,   /* rd, imm20             — opcode only                   */
    FMT_J    /* rd, imm21(PC)         — opcode only                   */
} InstrFmt;

/* One row in the instruction table */
typedef struct {
    const char *name;    /* mnemonic (lower-case)  */
    InstrFmt    fmt;     /* encoding format         */
    uint8_t     opcode;  /* bits [6:0]              */
    uint8_t     funct3;  /* bits [14:12]; 0 for U/J */
    uint8_t     funct7;  /* bits [31:25]; 0 if N/A  */
} InstrEntry;

/* Flat table of all supported instructions; terminated by a NULL-name entry */
extern const InstrEntry INSTR_TABLE[];

/* Look up an entry by mnemonic.
 * Returns a pointer into INSTR_TABLE, or NULL if not found. */
const InstrEntry *instr_lookup(const char *name);

#endif /* INSTR_TABLE_H */
