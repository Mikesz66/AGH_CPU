#include <stdbool.h>
#include "interpreter.h"

void cpu_reset(cpu_t *cpu) {
	if (!cpu) {
		fprintf(stderr, "No cpu - NULL pointer\n");
		return;
	}

	cpu->pc = 0;
	cpu->mar = 0;
	cpu->ir = 0;
	cpu->a = 0;
	cpu->b = 0;
	cpu->out = 0;
	cpu->flag_c = 0;
	cpu->flag_z = 0;
	cpu->step = 0;
	cpu->cycles = 0UL;
	cpu->halted = false;
}

void cpu_load_ram(cpu_t *cpu, uint8_t ram[RAM_SIZE]) {
	for (int i = 0; i < RAM_SIZE; i++) {
		cpu->ram[i] = ram[i];
	}
}

static void set_flags(cpu_t *cpu, int carry, uint8_t result) {
	cpu->flag_c = carry ? 1 : 0;
	cpu->flag_z = (result == 0);
}

step_status_t cpu_step(cpu_t *cpu) {
	if (cpu->halted) return STEP_HALTED;
	if (cpu->step > 4) cpu->step = 0;

	switch (cpu->step) {
		case 0:
			cpu->mar = cpu->pc;
			break;
		case 1:
			cpu->ir = cpu->ram[cpu->mar];
			cpu->pc = (cpu->pc + 1) & 0x0F;
			break;
		case 2:
			switch (cpu->ir >> 4) {
				case OP_LDA:
				case OP_ADD:
				case OP_SUB:
				case OP_STA:
					cpu->mar = cpu->ir & 0x0F;
					break;
				case OP_LDI:
					cpu->a = cpu->ir & 0x0F;
					break;
				case OP_JMP:
					cpu->pc = cpu->ir & 0x0F;
					break;
				case OP_JC:
					if (cpu->flag_c) cpu->pc = cpu->ir & 0x0F;
					break;
				case OP_JZ:
					if (cpu->flag_z) cpu->pc = cpu->ir & 0x0F;
					break;
				case OP_OUT:
					cpu->out = cpu->a;
					break;
				case OP_HLT:
					cpu->halted = true;
					break;
				default:
					break;
			}
			break;
		case 3:
			switch (cpu->ir >> 4) {
				case OP_LDA:
					cpu->a = cpu->ram[cpu->mar];
					break;
				case OP_ADD:
				case OP_SUB:
					cpu->b = cpu->ram[cpu->mar];
					break;
				case OP_STA:
					cpu->ram[cpu->mar] = cpu->a;
					break;
				default:
					break;
			}
			break;
		case 4:
			switch (cpu->ir >> 4) {
				case OP_ADD: {
					uint16_t sum = (uint16_t)cpu->a + cpu->b;
					cpu->a = sum & 0xFF;
					set_flags(cpu, sum > 0xFF, cpu->a);
					break;
				}
				case OP_SUB: {
					uint16_t diff = (uint16_t)cpu->a + (uint8_t)~cpu->b + 1;
					cpu->a = diff & 0xFF;
					set_flags(cpu, diff > 0xFF, cpu->a);
					break;
				}
				default:
					break;
			}
			break;
		default:
			cpu->step = 0;
	}
	cpu->cycles++;
	cpu->step++;
	return STEP_OK;
}

step_status_t cpu_run(cpu_t *cpu, unsigned long max_steps) {
	for (unsigned long i = 0; i < max_steps; i++) {
		step_status_t s = cpu_step(cpu);
		if (s != STEP_OK) return s;
	}
	return STEP_OK;
}
