#ifndef PRINT_BC_H
#define PRINT_BC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CODE_LEN 12
#define WILDCARD '?'

unsigned int count_instructions(size_t n, char * filepath);
// void test();
unsigned int count_big_instruction(size_t n, char * filepath);

#endif