#ifndef ISA_H
#define ISA_H

#include <stdint.h>

#define RAM_SIZE 16
typedef enum {
	OP_NOP = 0x0, OP_LDA = 0x1, OP_ADD = 0x2, OP_SUB = 0x3,
	OP_STA = 0x4, OP_LDI = 0x5, OP_JMP = 0x6, OP_JC  = 0x7,
	OP_JZ  = 0x8, OP_OUT = 0xE, OP_HLT = 0xF
} opcode_t;

typedef struct {
	const char *mnemonic;
	opcode_t    opcode;
	int	    has_operand;
} isa_entry_t;

const isa_entry_t *isa_find_by_name(const char *name);	// dla loadera
const isa_entry_t *isa_find_by_opcode(uint8_t opcode);	// dla debuggera

#endif
