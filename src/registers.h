#ifndef REGISTERS_H
#define REGISTERS_H

/* Parse a RISC-V register name "x0" .. "x31".
 * Returns the register number (0-31), or -1 for invalid input. */
int parse_register(const char *name);

#endif /* REGISTERS_H */
