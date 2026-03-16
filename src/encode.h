#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

/*
 * RV32I instruction encoders.
 * Each function packs the supplied fields into the 32-bit binary layout
 * described in the RISC-V Unprivileged ISA specification.
 *
 * Register numbers must be 0-31.
 * Immediates are sign-extended integers; only the relevant low-order bits
 * are used (the caller is responsible for passing a value that fits).
 */

/*
 * R-type: funct7[31:25] | rs2[24:20] | rs1[19:15] | funct3[14:12]
 *         | rd[11:7] | opcode[6:0]
 */
uint32_t encode_r(uint8_t opcode, uint8_t rd, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, uint8_t funct7);

/*
 * I-type: imm[11:0][31:20] | rs1[19:15] | funct3[14:12]
 *         | rd[11:7] | opcode[6:0]
 */
uint32_t encode_i(uint8_t opcode, uint8_t rd, uint8_t funct3,
                  uint8_t rs1,    int32_t imm);

/*
 * S-type: imm[11:5][31:25] | rs2[24:20] | rs1[19:15] | funct3[14:12]
 *         | imm[4:0][11:7] | opcode[6:0]
 */
uint32_t encode_s(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, int32_t imm);

/*
 * B-type: imm[12|10:5][31:25] | rs2[24:20] | rs1[19:15] | funct3[14:12]
 *         | imm[4:1|11][11:7] | opcode[6:0]
 */
uint32_t encode_b(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, int32_t imm);

/*
 * U-type: imm[31:12][31:12] | rd[11:7] | opcode[6:0]
 * (imm is the full 32-bit value; bits [11:0] are zeroed)
 */
uint32_t encode_u(uint8_t opcode, uint8_t rd, int32_t imm);

/*
 * J-type: imm[20|10:1|11|19:12][31:12] | rd[11:7] | opcode[6:0]
 */
uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm);

#endif /* ENCODE_H */
