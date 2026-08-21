#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdlib.h>

#include "../include/equation_solving.h"
#include "../include/io.h"

int main(){
    printf("# Square equation solver\n");
    printf("(c) SUT, 2026 \n\n");
    
    double a = 0, b = 0, c = 0, x1 = 0, x2 = 0;
    int inputCount = Input(&a, &b, &c);
    if (!CheckInput(inputCount, a, b, c)){
        printf("Incorrect coefficient values were entered.");
        return EXIT_FAILURE;
    };

    int nRoots = SolveEquation(a, b, c, &x1, &x2);
    Output(nRoots, x1, x2);
}
