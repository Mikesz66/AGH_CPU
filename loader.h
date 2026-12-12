#ifndef LOADER_H
#define LOADER_H

#include <stdint.h>
#include "isa.h"

typdef enum {
	LOAD_OK = 0,
	LOAD_ERR_IO,
	LOAD_ERR_UNKNOWN_MNEMONIC,
	LOAD_ERR_BAD_OPERAND,	// brak lub poza zakresem 0..15
	LOAD_ERR_PROGRAM_TOO_LONG	// > 16 bajtów
} load_status_t;

typdef struct {
	load_status_t code;
	int line;
	char msg[128];
} load_error_t;

load_status_t load_program(const char *path,
			   uint8_t ram[RAM_SIZE],
			   load_error_t *err);

#endif
