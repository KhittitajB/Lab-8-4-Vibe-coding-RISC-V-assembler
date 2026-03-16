#include <assert.h>
#include <stdint.h>
#include "encode.h"

int main(void) {

    /* ==============================================================
     * R-type
     * ============================================================== */

    /* add x1, x2, x3  →  0x003100B3
     * funct7=0x00, rs2=3, rs1=2, funct3=0, rd=1, opcode=0x33 */
    assert(encode_r(0x33, 1, 0x0, 2, 3, 0x00) == 0x003100B3u);

    /* sub x1, x2, x3  →  0x403100B3
     * funct7=0x20 distinguishes sub from add */
    assert(encode_r(0x33, 1, 0x0, 2, 3, 0x20) == 0x403100B3u);

    /* sra x5, x6, x7  — cross-check via manual bit packing */
    {
        uint32_t expected = (0x20u << 25) | (7u << 20) | (6u << 15)
                          | (0x5u << 12) | (5u << 7)  | 0x33u;
        assert(encode_r(0x33, 5, 0x5, 6, 7, 0x20) == expected);
    }

    /* ==============================================================
     * I-type
     * ============================================================== */

    /* addi x1, x0, 5  →  0x00500093 */
    assert(encode_i(0x13, 1, 0x0, 0, 5) == 0x00500093u);

    /* addi x1, x0, -1  — imm 0xFFF sign-extended  →  0xFFF00093 */
    assert(encode_i(0x13, 1, 0x0, 0, -1) == 0xFFF00093u);

    /* lw x2, 8(x1)  →  opcode=0x03, funct3=0x2, rd=2, rs1=1, imm=8
     * = (8<<20)|(1<<15)|(2<<12)|(2<<7)|0x03 = 0x0080A103 */
    assert(encode_i(0x03, 2, 0x2, 1, 8) == 0x0080A103u);

    /* jalr x0, x1, 0  →  opcode=0x67, funct3=0, rd=0, rs1=1, imm=0
     * = 0x00008067 */
    assert(encode_i(0x67, 0, 0x0, 1, 0) == 0x00008067u);

    /* ==============================================================
     * S-type
     * ============================================================== */

    /* sw x2, 8(x1)  →  opcode=0x23, funct3=0x2, rs1=1, rs2=2, imm=8
     * imm[11:5]=0b0000000, imm[4:0]=0b01000
     * = 0x0020A423 */
    assert(encode_s(0x23, 0x2, 1, 2, 8) == 0x0020A423u);

    /* sw x3, -4(x5)  →  imm=-4 (0b111111111100)
     * imm[11:5]=0b1111111, imm[4:0]=0b11100
     * manual: (0x7F<<25)|(3<<20)|(5<<15)|(2<<12)|(0x1C<<7)|0x23
     * = 0xFE32AE23 */
    {
        uint32_t expected = ((uint32_t)0x7F << 25) | (3u << 20) | (5u << 15)
                          | (0x2u << 12) | (0x1Cu << 7) | 0x23u;
        assert(encode_s(0x23, 0x2, 5, 3, -4) == expected);
    }

    /* ==============================================================
     * B-type
     * ============================================================== */

    /* beq x1, x2, 8  →  opcode=0x63, funct3=0x0, rs1=1, rs2=2, imm=8
     * imm[12]=0, imm[11]=0, imm[10:5]=0, imm[4:1]=0b0100
     * = 0x00208463 */
    assert(encode_b(0x63, 0x0, 1, 2, 8) == 0x00208463u);

    /* bne x3, x4, -8  →  imm=-8 (0b1111111111000)
     * imm[12]=1, imm[11]=1, imm[10:5]=0b111111, imm[4:1]=0b1100
     * manual: (1<<31)|(0x3F<<25)|(4<<20)|(3<<15)|(1<<12)|(0xC<<8)|(1<<7)|0x63
     * = 0xFE419CE3 */
    {
        uint32_t expected = (1u << 31) | ((uint32_t)0x3F << 25)
                          | (4u << 20) | (3u << 15) | (0x1u << 12)
                          | (0xCu << 8) | (1u << 7) | 0x63u;
        assert(encode_b(0x63, 0x1, 3, 4, -8) == expected);
    }

    /* ==============================================================
     * U-type
     * ============================================================== */

    /* lui x1, 0x12345  →  opcode=0x37, rd=1, imm=0x12345000
     * = 0x123450B7 */
    assert(encode_u(0x37, 1, (int32_t)0x12345000u) == 0x123450B7u);

    /* auipc x0, 0  →  opcode=0x17, rd=0, imm=0  →  0x00000017 */
    assert(encode_u(0x17, 0, 0) == 0x00000017u);

    /* ==============================================================
     * J-type
     * ============================================================== */

    /* jal x1, 8  →  opcode=0x6F, rd=1, imm=8
     * imm[20]=0, imm[10:1]=0b0000000100, imm[11]=0, imm[19:12]=0
     * = 0x008000EF */
    assert(encode_j(0x6F, 1, 8) == 0x008000EFu);

    /* jal x0, 0  →  0x0000006F */
    assert(encode_j(0x6F, 0, 0) == 0x0000006Fu);

    /* jal x1, -4  →  imm=0xFFFFFFFC
     * imm[20]=1, imm[10:1]=0b1111111110, imm[11]=1, imm[19:12]=0b11111111
     * manual: (1<<31)|( 0x1FF<<22 ... actually via macro:
     * use cross-check */
    {
        int32_t  imm = -4;
        uint32_t expected =
              ((uint32_t)((imm >> 20) & 0x001) << 31)
            | ((uint32_t)((imm >>  1) & 0x3FF) << 21)
            | ((uint32_t)((imm >> 11) & 0x001) << 20)
            | ((uint32_t)((imm >> 12) & 0x0FF) << 12)
            | ((uint32_t)(1           & 0x01F) <<  7)
            | (uint32_t)0x6F;
        assert(encode_j(0x6F, 1, imm) == expected);
    }

    return 0;
}
