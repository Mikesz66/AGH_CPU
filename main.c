#include <stdio.h>
#include <stdlib.h>

#include "isa.h"
#include "loader.h"
#include "interpreter.h"
#include "debug.h"

int main(int argc, char **argv) {
	if (argc != 2) {
		fprintf(stderr, "Usage: sap <assembly file>\n");
		return 1;
	}

	cpu_t cpu;
	uint8_t image[RAM_SIZE] = {
		(OP_LDI << 4) | 0x04,
		(OP_ADD << 4) | 0x0F,
		(OP_OUT << 4),
		(OP_HLT << 4),
	};
	image[0x0F] = 1;
	load_error_t err;
	/*
	if (load_program(argv[1], image, &err) != LOAD_OK) {
		fprintf(stderr, "line %d: %s\n", err.line, err.msg);
		return 2;
	}
	*/

	cpu_reset(&cpu);
	cpu_load_ram(&cpu, image);
	// tymczasowo
	step_status_t s = cpu_run(&cpu, 30);
	printf("Wynik: %i\n", cpu.out);

	// debug dalej
}
