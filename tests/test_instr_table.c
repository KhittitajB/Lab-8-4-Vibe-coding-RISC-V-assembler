#include <assert.h>
#include <stddef.h>
#include "instr_table.h"

int main(void) {
    const InstrEntry *e;

    /* --- R-type: add / sub share opcode+funct3, differ in funct7 --- */
    e = instr_lookup("add");
    assert(e != NULL);
    assert(e->fmt    == FMT_R);
    assert(e->opcode == 0x33);
    assert(e->funct3 == 0x0);
    assert(e->funct7 == 0x00);

    e = instr_lookup("sub");
    assert(e != NULL);
    assert(e->fmt    == FMT_R);
    assert(e->opcode == 0x33);
    assert(e->funct3 == 0x0);
    assert(e->funct7 == 0x20);

    e = instr_lookup("sra");
    assert(e != NULL);
    assert(e->fmt    == FMT_R);
    assert(e->funct3 == 0x5);
    assert(e->funct7 == 0x20);

    /* --- I-type arithmetic --- */
    e = instr_lookup("addi");
    assert(e != NULL);
    assert(e->fmt    == FMT_I);
    assert(e->opcode == 0x13);
    assert(e->funct3 == 0x0);

    e = instr_lookup("srai");
    assert(e != NULL);
    assert(e->fmt    == FMT_I);
    assert(e->opcode == 0x13);
    assert(e->funct3 == 0x5);
    assert(e->funct7 == 0x20);

    /* --- I-type load --- */
    e = instr_lookup("lw");
    assert(e != NULL);
    assert(e->fmt    == FMT_I);
    assert(e->opcode == 0x03);
    assert(e->funct3 == 0x2);

    /* --- S-type store --- */
    e = instr_lookup("sw");
    assert(e != NULL);
    assert(e->fmt    == FMT_S);
    assert(e->opcode == 0x23);
    assert(e->funct3 == 0x2);

    /* --- B-type branch --- */
    e = instr_lookup("beq");
    assert(e != NULL);
    assert(e->fmt    == FMT_B);
    assert(e->opcode == 0x63);
    assert(e->funct3 == 0x0);

    e = instr_lookup("bne");
    assert(e != NULL);
    assert(e->funct3 == 0x1);

    /* --- U-type --- */
    e = instr_lookup("lui");
    assert(e != NULL);
    assert(e->fmt    == FMT_U);
    assert(e->opcode == 0x37);

    e = instr_lookup("auipc");
    assert(e != NULL);
    assert(e->fmt    == FMT_U);
    assert(e->opcode == 0x17);

    /* --- J-type --- */
    e = instr_lookup("jal");
    assert(e != NULL);
    assert(e->fmt    == FMT_J);
    assert(e->opcode == 0x6F);

    /* --- jalr (I-type jump) --- */
    e = instr_lookup("jalr");
    assert(e != NULL);
    assert(e->fmt    == FMT_I);
    assert(e->opcode == 0x67);

    /* --- system --- */
    e = instr_lookup("ecall");
    assert(e != NULL);
    assert(e->opcode == 0x73);

    /* --- not found --- */
    assert(instr_lookup("nop")    == NULL);
    assert(instr_lookup("")       == NULL);
    assert(instr_lookup(NULL)     == NULL);
    assert(instr_lookup("ADD")    == NULL); /* case-sensitive */

    return 0;
}
