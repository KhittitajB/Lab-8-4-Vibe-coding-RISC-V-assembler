# simple.s — a small self-contained RV32I program
# Computes sum = 1 + 2 + 3 + ... + 10 in x3

        addi x1, x0, 10     # x1 = 10  (loop limit)
        addi x2, x0, 1      # x2 = 1   (counter)
        addi x3, x0, 0      # x3 = 0   (accumulator)

loop:   add  x3, x3, x2     # sum += counter
        addi x2, x2, 1      # counter++
        bne  x2, x1, loop   # if counter != 10, repeat

        addi x4, x0, 0      # x4 = 0  (base address)
        sw   x3, 0(x4)      # store result to address 0

        ecall               # done
