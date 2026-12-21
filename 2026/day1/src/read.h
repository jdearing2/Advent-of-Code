#ifndef READ_H
#define READ_H

#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 8192
#define ARR_SIZE 1000
#define NUM_HIGHEST 3
#define NUM_LOWEST 3

int read_input_highest(char * filepath);
int read_input_lowest(char * filepath);

#endif