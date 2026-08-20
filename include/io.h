#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdbool.h>

#include "equation_types.h"

int Input(double* a, double* b, double* c);
bool CheckInput(int inputCount, double a, double b, double c);
void Output(int nRoots, double x1, double x2);

#endif