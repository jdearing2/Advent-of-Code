#ifndef COUNT_SQUARES_H
#define COUNT_SQUARES_H

// will error if either is too small
#define MAX_MAP_W 145
#define MAX_MAP_H 145

// defines how to read input data
#define FILL_C '#'
#define EMPT_C '.'

#include <stdio.h>
#include <stdlib.h>

unsigned int count_squares(char * filepath);
unsigned int count_rotated_squares(char * filepath);

#endif