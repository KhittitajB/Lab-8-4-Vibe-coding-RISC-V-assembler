addi x1, x0, 60
addi x2, x0, 0
addi x3, x0, 1
addi x4, x0, 512
main120: add x2, x2, x3
blk0: addi x5, x2, 1
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_0
addi x26, x0, 3
eq120_0: bne x24, x25, noteq120_0
addi x27, x0, 4
noteq120_0: blt x3, x1, lt120_0
addi x28, x0, 5
lt120_0: bge x1, x3, ge120_0
addi x29, x0, 6
ge120_0: bltu x3, x1, ltu120_0
addi x30, x0, 7
ltu120_0: bgeu x1, x3, geu120_0
addi x31, x0, 8
geu120_0: addi x2, x2, 1
bne x2, x1, blk1
blk1: addi x5, x2, 2
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_1
addi x26, x0, 3
eq120_1: bne x24, x25, noteq120_1
addi x27, x0, 4
noteq120_1: blt x3, x1, lt120_1
addi x28, x0, 5
lt120_1: bge x1, x3, ge120_1
addi x29, x0, 6
ge120_1: bltu x3, x1, ltu120_1
addi x30, x0, 7
ltu120_1: bgeu x1, x3, geu120_1
addi x31, x0, 8
geu120_1: addi x2, x2, 1
bne x2, x1, blk2
blk2: addi x5, x2, 3
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_2
addi x26, x0, 3
eq120_2: bne x24, x25, noteq120_2
addi x27, x0, 4
noteq120_2: blt x3, x1, lt120_2
addi x28, x0, 5
lt120_2: bge x1, x3, ge120_2
addi x29, x0, 6
ge120_2: bltu x3, x1, ltu120_2
addi x30, x0, 7
ltu120_2: bgeu x1, x3, geu120_2
addi x31, x0, 8
geu120_2: addi x2, x2, 1
bne x2, x1, blk3
blk3: addi x5, x2, 4
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_3
addi x26, x0, 3
eq120_3: bne x24, x25, noteq120_3
addi x27, x0, 4
noteq120_3: blt x3, x1, lt120_3
addi x28, x0, 5
lt120_3: bge x1, x3, ge120_3
addi x29, x0, 6
ge120_3: bltu x3, x1, ltu120_3
addi x30, x0, 7
ltu120_3: bgeu x1, x3, geu120_3
addi x31, x0, 8
geu120_3: addi x2, x2, 1
bne x2, x1, blk4
blk4: addi x5, x2, 5
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_4
addi x26, x0, 3
eq120_4: bne x24, x25, noteq120_4
addi x27, x0, 4
noteq120_4: blt x3, x1, lt120_4
addi x28, x0, 5
lt120_4: bge x1, x3, ge120_4
addi x29, x0, 6
ge120_4: bltu x3, x1, ltu120_4
addi x30, x0, 7
ltu120_4: bgeu x1, x3, geu120_4
addi x31, x0, 8
geu120_4: addi x2, x2, 1
bne x2, x1, blk5
blk5: addi x5, x2, 6
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_5
addi x26, x0, 3
eq120_5: bne x24, x25, noteq120_5
addi x27, x0, 4
noteq120_5: blt x3, x1, lt120_5
addi x28, x0, 5
lt120_5: bge x1, x3, ge120_5
addi x29, x0, 6
ge120_5: bltu x3, x1, ltu120_5
addi x30, x0, 7
ltu120_5: bgeu x1, x3, geu120_5
addi x31, x0, 8
geu120_5: addi x2, x2, 1
bne x2, x1, blk6
blk6: addi x5, x2, 7
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_6
addi x26, x0, 3
eq120_6: bne x24, x25, noteq120_6
addi x27, x0, 4
noteq120_6: blt x3, x1, lt120_6
addi x28, x0, 5
lt120_6: bge x1, x3, ge120_6
addi x29, x0, 6
ge120_6: bltu x3, x1, ltu120_6
addi x30, x0, 7
ltu120_6: bgeu x1, x3, geu120_6
addi x31, x0, 8
geu120_6: addi x2, x2, 1
bne x2, x1, blk7
blk7: addi x5, x2, 8
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_7
addi x26, x0, 3
eq120_7: bne x24, x25, noteq120_7
addi x27, x0, 4
noteq120_7: blt x3, x1, lt120_7
addi x28, x0, 5
lt120_7: bge x1, x3, ge120_7
addi x29, x0, 6
ge120_7: bltu x3, x1, ltu120_7
addi x30, x0, 7
ltu120_7: bgeu x1, x3, geu120_7
addi x31, x0, 8
geu120_7: addi x2, x2, 1
bne x2, x1, blk8
blk8: addi x5, x2, 9
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_8
addi x26, x0, 3
eq120_8: bne x24, x25, noteq120_8
addi x27, x0, 4
noteq120_8: blt x3, x1, lt120_8
addi x28, x0, 5
lt120_8: bge x1, x3, ge120_8
addi x29, x0, 6
ge120_8: bltu x3, x1, ltu120_8
addi x30, x0, 7
ltu120_8: bgeu x1, x3, geu120_8
addi x31, x0, 8
geu120_8: addi x2, x2, 1
bne x2, x1, blk9
blk9: addi x5, x2, 10
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_9
addi x26, x0, 3
eq120_9: bne x24, x25, noteq120_9
addi x27, x0, 4
noteq120_9: blt x3, x1, lt120_9
addi x28, x0, 5
lt120_9: bge x1, x3, ge120_9
addi x29, x0, 6
ge120_9: bltu x3, x1, ltu120_9
addi x30, x0, 7
ltu120_9: bgeu x1, x3, geu120_9
addi x31, x0, 8
geu120_9: addi x2, x2, 1
bne x2, x1, blk10
blk10: addi x5, x2, 11
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_10
addi x26, x0, 3
eq120_10: bne x24, x25, noteq120_10
addi x27, x0, 4
noteq120_10: blt x3, x1, lt120_10
addi x28, x0, 5
lt120_10: bge x1, x3, ge120_10
addi x29, x0, 6
ge120_10: bltu x3, x1, ltu120_10
addi x30, x0, 7
ltu120_10: bgeu x1, x3, geu120_10
addi x31, x0, 8
geu120_10: addi x2, x2, 1
bne x2, x1, blk11
blk11: addi x5, x2, 12
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_11
addi x26, x0, 3
eq120_11: bne x24, x25, noteq120_11
addi x27, x0, 4
noteq120_11: blt x3, x1, lt120_11
addi x28, x0, 5
lt120_11: bge x1, x3, ge120_11
addi x29, x0, 6
ge120_11: bltu x3, x1, ltu120_11
addi x30, x0, 7
ltu120_11: bgeu x1, x3, geu120_11
addi x31, x0, 8
geu120_11: addi x2, x2, 1
bne x2, x1, blk12
blk12: addi x5, x2, 13
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_12
addi x26, x0, 3
eq120_12: bne x24, x25, noteq120_12
addi x27, x0, 4
noteq120_12: blt x3, x1, lt120_12
addi x28, x0, 5
lt120_12: bge x1, x3, ge120_12
addi x29, x0, 6
ge120_12: bltu x3, x1, ltu120_12
addi x30, x0, 7
ltu120_12: bgeu x1, x3, geu120_12
addi x31, x0, 8
geu120_12: addi x2, x2, 1
bne x2, x1, blk13
blk13: addi x5, x2, 14
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_13
addi x26, x0, 3
eq120_13: bne x24, x25, noteq120_13
addi x27, x0, 4
noteq120_13: blt x3, x1, lt120_13
addi x28, x0, 5
lt120_13: bge x1, x3, ge120_13
addi x29, x0, 6
ge120_13: bltu x3, x1, ltu120_13
addi x30, x0, 7
ltu120_13: bgeu x1, x3, geu120_13
addi x31, x0, 8
geu120_13: addi x2, x2, 1
bne x2, x1, blk14
blk14: addi x5, x2, 15
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_14
addi x26, x0, 3
eq120_14: bne x24, x25, noteq120_14
addi x27, x0, 4
noteq120_14: blt x3, x1, lt120_14
addi x28, x0, 5
lt120_14: bge x1, x3, ge120_14
addi x29, x0, 6
ge120_14: bltu x3, x1, ltu120_14
addi x30, x0, 7
ltu120_14: bgeu x1, x3, geu120_14
addi x31, x0, 8
geu120_14: addi x2, x2, 1
bne x2, x1, blk15
blk15: addi x5, x2, 16
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_15
addi x26, x0, 3
eq120_15: bne x24, x25, noteq120_15
addi x27, x0, 4
noteq120_15: blt x3, x1, lt120_15
addi x28, x0, 5
lt120_15: bge x1, x3, ge120_15
addi x29, x0, 6
ge120_15: bltu x3, x1, ltu120_15
addi x30, x0, 7
ltu120_15: bgeu x1, x3, geu120_15
addi x31, x0, 8
geu120_15: addi x2, x2, 1
bne x2, x1, blk16
blk16: addi x5, x2, 17
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_16
addi x26, x0, 3
eq120_16: bne x24, x25, noteq120_16
addi x27, x0, 4
noteq120_16: blt x3, x1, lt120_16
addi x28, x0, 5
lt120_16: bge x1, x3, ge120_16
addi x29, x0, 6
ge120_16: bltu x3, x1, ltu120_16
addi x30, x0, 7
ltu120_16: bgeu x1, x3, geu120_16
addi x31, x0, 8
geu120_16: addi x2, x2, 1
bne x2, x1, blk17
blk17: addi x5, x2, 18
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_17
addi x26, x0, 3
eq120_17: bne x24, x25, noteq120_17
addi x27, x0, 4
noteq120_17: blt x3, x1, lt120_17
addi x28, x0, 5
lt120_17: bge x1, x3, ge120_17
addi x29, x0, 6
ge120_17: bltu x3, x1, ltu120_17
addi x30, x0, 7
ltu120_17: bgeu x1, x3, geu120_17
addi x31, x0, 8
geu120_17: addi x2, x2, 1
bne x2, x1, blk18
blk18: addi x5, x2, 19
sub x6, x5, x3
sll x7, x6, x3
srl x8, x7, x3
sra x9, x8, x3
xor x10, x9, x2
or x11, x10, x4
and x12, x11, x4
slti x13, x12, 1000
sltiu x14, x12, 1000
xori x15, x12, 31
ori x16, x15, 7
andi x17, x16, 63
slli x18, x17, 1
srli x19, x18, 1
srai x20, x19, 1
sw x20, 0(x4)
lw x21, 0(x4)
sh x21, 4(x4)
lh x22, 4(x4)
sb x22, 8(x4)
lb x23, 8(x4)
lhu x24, 4(x4)
lbu x25, 8(x4)
beq x24, x25, eq120_18
addi x26, x0, 3
eq120_18: bne x24, x25, noteq120_18
addi x27, x0, 4
noteq120_18: blt x3, x1, lt120_18
addi x28, x0, 5
lt120_18: bge x1, x3, ge120_18
addi x29, x0, 6
ge120_18: bltu x3, x1, ltu120_18
addi x30, x0, 7
ltu120_18: bgeu x1, x3, geu120_18
addi x31, x0, 8
geu120_18: addi x2, x2, 1
bne x2, x1, tail120
tail120: auipc x5, 2
lui x6, 3
add x7, x5, x6
jal x8, done120
addi x9, x0, 123
done120: addi x10, x8, 0
ecall
