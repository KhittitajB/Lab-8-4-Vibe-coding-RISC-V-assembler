#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "assembler.h"

/* ----------------------------------------------------------------
 * Helper: assemble a NULL-terminated string array and assert success.
 * ---------------------------------------------------------------- */
static AssembleResult asm_ok(const char **lines, int n) {
    AssembleResult r;
    int rc = assemble(lines, n, &r);
    assert(rc == 0);
    return r;
}

int main(void) {
    AssembleResult r;

    /* ==============================================================
     * 1. R-type: add x1, x2, x3
     *    encode_r(0x33, 1, 0, 2, 3, 0x00) = 0x003100B3
     * ============================================================== */
    {
        const char *prog[] = { "add x1, x2, x3" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x003100B3u);
    }

    /* ==============================================================
     * 2. I-type arithmetic: addi x1, x0, 5
     *    encode_i(0x13, 1, 0, 0, 5) = 0x00500093
     * ============================================================== */
    {
        const char *prog[] = { "addi x1, x0, 5" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x00500093u);
    }

    /* ==============================================================
     * 3. I-type load: lw x1, 8(x2)
     *    encode_i(0x03, 1, 2, 2, 8) = 0x00812083
     * ============================================================== */
    {
        const char *prog[] = { "lw x1, 8(x2)" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x00812083u);
    }

    /* ==============================================================
     * 4. S-type store: sw x3, 4(x2)
     *    encode_s(0x23, 2, 2, 3, 4) = 0x00312223
     * ============================================================== */
    {
        const char *prog[] = { "sw x3, 4(x2)" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x00312223u);
    }

    /* ==============================================================
     * 5. B-type with a FORWARD label
     *    PC=0: beq x1, x2, done  →  offset = 8-0 = 8  →  0x00208463
     *    PC=4: add x3, x4, x5                           →  0x005201B3
     *    PC=8: done: addi x6, x0, 0                     →  0x00000313
     * ============================================================== */
    {
        const char *prog[] = {
            "beq x1, x2, done",
            "add x3, x4, x5",
            "done: addi x6, x0, 0"
        };
        r = asm_ok(prog, 3);
        assert(r.count == 3);
        assert(r.words[0] == 0x00208463u);
        assert(r.words[1] == 0x005201B3u);
        assert(r.words[2] == 0x00000313u);
    }

    /* ==============================================================
     * 6. U-type: lui x1, 1
     *    encode_u(0x37, 1, 1<<12) = 0x000010B7
     * ============================================================== */
    {
        const char *prog[] = { "lui x1, 1" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x000010B7u);
    }

    /* ==============================================================
     * 7. J-type with a FORWARD label
     *    PC=0: jal x1, target  →  offset = 8-0 = 8  →  0x008000EF
     *    PC=4: add x0, x0, x0                        →  0x00000033
     *    PC=8: target: addi x2, x0, 1                →  0x00100113
     * ============================================================== */
    {
        const char *prog[] = {
            "jal x1, target",
            "add x0, x0, x0",
            "target: addi x2, x0, 1"
        };
        r = asm_ok(prog, 3);
        assert(r.count == 3);
        assert(r.words[0] == 0x008000EFu);
        assert(r.words[1] == 0x00000033u);
        assert(r.words[2] == 0x00100113u);
    }

    /* ==============================================================
     * 8. I-type shift: srai x1, x2, 1
     *    funct7=0x20 packed into top imm bits: imm = (0x20<<5)|1 = 0x401
     *    encode_i(0x13, 1, 5, 2, 0x401) = 0x40115093
     * ============================================================== */
    {
        const char *prog[] = { "srai x1, x2, 1" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x40115093u);
    }

    /* ==============================================================
     * 9. System: ecall
     * ============================================================== */
    {
        const char *prog[] = { "ecall" };
        r = asm_ok(prog, 1);
        assert(r.count == 1);
        assert(r.words[0] == 0x00000073u);
    }

    /* ==============================================================
     * 10. Multi-instruction program with negative branch offset
     *     PC=0: addi x1, x0, 0                       →  0x00000093
     *     PC=4: loop: addi x1, x1, 1                 →  0x00108093
     *     PC=8: bne  x1, x2, loop  offset = 4-8 = -4 →  0xFE209EE3
     * ============================================================== */
    {
        const char *prog[] = {
            "addi x1, x0, 0",
            "loop: addi x1, x1, 1",
            "bne x1, x2, loop"
        };
        r = asm_ok(prog, 3);
        assert(r.count == 3);
        assert(r.words[0] == 0x00000093u);
        assert(r.words[1] == 0x00108093u);
        /* bne x1, x2, loop: rs1=1, rs2=2, imm=-4
         * encode_b(0x63, 1, 1, 2, -4) */
        {
            uint32_t expected;
            /* imm=-4 = 0b...11111111100
             * bit[12]=1, bits[10:5]=0b111111, bits[4:1]=0b1110, bit[11]=1 */
            expected = (1u   << 31)          /* imm[12]    */
                     | (0x3Fu << 25)          /* imm[10:5]  */
                     | (2u   << 20)           /* rs2        */
                     | (1u   << 15)           /* rs1        */
                     | (0x1u << 12)           /* funct3     */
                     | (0xEu <<  8)           /* imm[4:1]   */
                     | (1u   <<  7)           /* imm[11]    */
                     | 0x63u;                 /* opcode     */
            assert(r.words[2] == expected);
        }
    }

    /* ==============================================================
     * 11. Error: undefined label
     * ============================================================== */
    {
        const char *prog[] = { "beq x1, x2, nowhere" };
        AssembleResult er;
        assert(assemble(prog, 1, &er) == -1);
        assert(er.error_line == 0);
    }

    /* ==============================================================
     * 12. Error: duplicate label
     * ============================================================== */
    {
        const char *prog[] = {
            "loop: addi x1, x0, 1",
            "loop: addi x2, x0, 2"
        };
        AssembleResult er;
        assert(assemble(prog, 2, &er) == -1);
        assert(er.error_line == 1);
    }

    return 0;
}
