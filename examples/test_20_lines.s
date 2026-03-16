addi x1, x0, 10
addi x2, x0, 1
addi x3, x0, 0
addi x4, x0, 100
addi x5, x0, 0
loop20: add x3, x3, x2
sll x6, x2, x5
or x7, x6, x3
and x8, x7, x4
xor x9, x8, x2
slt x10, x2, x1
sltu x11, x2, x1
addi x2, x2, 1
bne x2, x1, loop20
sw x3, 0(x4)
lw x12, 0(x4)
jal x13, tail20
addi x14, x0, 999
tail20: addi x14, x0, 42
addi x15, x13, 0
jalr x0, x15, 0
addi x16, x0, 7
addi x17, x16, -3
ecall
