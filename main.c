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
	uint8_t image[RAM_SIZE];
	load_error_t err;

	if (load_program(argv[1], image, &err) != LOAD_OK) {
		fprintf(stderr, "line %d: %s\n", err.line, err.msg);
		return 2;
	}

	cpu_reset(&cpu);
	cpu_load_program(&cpu, image);
	// debug dalej
}
