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
	cpu->cycles = 0UL;
}

void cpu_load_ram(cpu_t *cpu, uint8_t ram[RAM_SIZE]) {
	for (int i = 0; i < RAM_SIZE; i++) {
		cpu->ram[i] = ram[i];
	}
}
