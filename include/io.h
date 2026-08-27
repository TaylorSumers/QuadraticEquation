#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdbool.h>

#include "equation_solving.h"

int Input(double* a, double* b, double* c);
bool CheckInput(int inputCount, double a, double b, double c);
void Output(RootAmount nRoots, double x1, double x2);

#endif