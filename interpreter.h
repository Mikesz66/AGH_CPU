#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <stdint.h>
#include <stdio.h>
#include "isa.h"

typedef struct {
	uint8_t pc;	// 4 bity
	uint8_t mar;	// 4 bity
	uint8_t ir;	// 8 bitów
	uint8_t a, b;	// rejestry
	uint8_t out;	// rejestr output
	uint8_t flag_c, flag_z;
	uint8_t step;
	uint8_t ram[RAM_SIZE];
	int	halted;
	unsigned long cycles;
} cpu_t;

typedef enum {
	STEP_OK = 0,
	STEP_HALTED,
	STEP_BAD_OPCODE,
} step_status_t;

void cpu_reset(cpu_t *cpu);
void cpu_load_ram(cpu_t *cpu, uint8_t ram[RAM_SIZE]);
step_status_t cpu_step(cpu_t *cpu);
step_status_t cpu_run(cpu_t *cpu, unsigned long max_steps);

#endif
