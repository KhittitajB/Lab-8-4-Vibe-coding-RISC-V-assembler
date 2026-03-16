#include "encode.h"

uint32_t encode_r(uint8_t opcode, uint8_t rd, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, uint8_t funct7) {
    return ((uint32_t)(funct7 & 0x7F) << 25)
         | ((uint32_t)(rs2    & 0x1F) << 20)
         | ((uint32_t)(rs1    & 0x1F) << 15)
         | ((uint32_t)(funct3 & 0x07) << 12)
         | ((uint32_t)(rd     & 0x1F) <<  7)
         | ((uint32_t)(opcode & 0x7F));
}

uint32_t encode_i(uint8_t opcode, uint8_t rd, uint8_t funct3,
                  uint8_t rs1,    int32_t imm) {
    return ((uint32_t)(imm    & 0xFFF) << 20)
         | ((uint32_t)(rs1    & 0x1F)  << 15)
         | ((uint32_t)(funct3 & 0x07)  << 12)
         | ((uint32_t)(rd     & 0x1F)  <<  7)
         | ((uint32_t)(opcode & 0x7F));
}

uint32_t encode_s(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, int32_t imm) {
    return ((uint32_t)((imm >> 5) & 0x7F) << 25)
         | ((uint32_t)(rs2        & 0x1F) << 20)
         | ((uint32_t)(rs1        & 0x1F) << 15)
         | ((uint32_t)(funct3     & 0x07) << 12)
         | ((uint32_t)(imm        & 0x1F) <<  7)
         | ((uint32_t)(opcode     & 0x7F));
}

uint32_t encode_b(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1,    uint8_t rs2, int32_t imm) {
    return ((uint32_t)((imm >> 12) & 0x01) << 31)
         | ((uint32_t)((imm >>  5) & 0x3F) << 25)
         | ((uint32_t)(rs2         & 0x1F) << 20)
         | ((uint32_t)(rs1         & 0x1F) << 15)
         | ((uint32_t)(funct3      & 0x07) << 12)
         | ((uint32_t)((imm >>  1) & 0x0F) <<  8)
         | ((uint32_t)((imm >> 11) & 0x01) <<  7)
         | ((uint32_t)(opcode      & 0x7F));
}

uint32_t encode_u(uint8_t opcode, uint8_t rd, int32_t imm) {
    return ((uint32_t)(imm) & 0xFFFFF000u)
         | ((uint32_t)(rd     & 0x1F) << 7)
         | ((uint32_t)(opcode & 0x7F));
}

uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm) {
    return ((uint32_t)((imm >> 20) & 0x001) << 31)
         | ((uint32_t)((imm >>  1) & 0x3FF) << 21)
         | ((uint32_t)((imm >> 11) & 0x001) << 20)
         | ((uint32_t)((imm >> 12) & 0x0FF) << 12)
         | ((uint32_t)(rd          & 0x01F) <<  7)
         | ((uint32_t)(opcode      & 0x07F));
}
