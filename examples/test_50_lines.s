addi x1, x0, 20
addi x2, x0, 1
addi x3, x0, 0
addi x4, x0, 256
addi x5, x0, 3
addi x6, x0, 0
outer50: add x3, x3, x2
addi x7, x2, 0
inner50: addi x6, x6, 1
add x8, x7, x6
sub x9, x8, x2
sll x10, x9, x5
srl x11, x10, x5
sra x12, x11, x5
xor x13, x12, x8
or x14, x13, x3
and x15, x14, x4
slti x16, x15, 100
sltiu x17, x15, 100
xori x18, x15, 15
ori x19, x18, 8
andi x20, x19, 31
slli x21, x20, 1
srli x22, x21, 1
srai x23, x22, 1
sh x23, 4(x4)
lhu x24, 4(x4)
sb x24, 8(x4)
lbu x25, 8(x4)
beq x16, x17, eq50
addi x26, x0, 99
eq50: bge x7, x5, after_inner50
addi x7, x7, 1
jal x27, inner50
after_inner50: blt x2, x1, cont50
jal x0, done50
cont50: addi x2, x2, 1
bltu x2, x1, outer50
bgeu x2, x1, done50
addi x28, x0, 1
done50: auipc x29, 1
lui x30, 2
add x31, x29, x30
sw x31, 12(x4)
lw x5, 12(x4)
addi x6, x5, -1
addi x7, x6, -1
addi x8, x7, -1
addi x9, x8, -1
addi x10, x9, -1
addi x11, x10, -1
addi x12, x11, -1
addi x13, x12, -1
addi x14, x13, -1
addi x15, x14, -1
ecall
