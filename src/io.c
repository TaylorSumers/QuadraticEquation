#include "io.h"

#define MAX_INPUT_SIZE 64

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Reads the coefficients of equation from console
//!
//! @param [in] a   Pointer to the a‐coefficient
//! @param [in] b   Pointer to the b-coefficient
//! @param [in] c   Pointer to the c-coefficient
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
int Input(double* a, double* b, double* c){
    assert(a);
    assert(b);
    assert(c);

    char line[MAX_INPUT_SIZE];
    char extra = '\0';

    printf("Enter a, b, c: ");

    if (fgets(line, MAX_INPUT_SIZE, stdin) == NULL) {
        return EOF;
    }

    return sscanf(
        line,
        "%lg %lg %lg %c",
        a,
        b,
        c,
        &extra
    );
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks the coefficients
//!
//! @param [in] a           a‐coefficient
//! @param [in] b           b-coefficient
//! @param [in] c           c-coefficient
//! @param [in] inputCount  Amount of correctly written values (result of Input function) 
//!
//! @return true - if all the coefficients is correct finite numbers
//!         false - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool CheckInput(int inputCount, double a, double b, double c){
    return inputCount == 3 && isfinite(a) && isfinite(b) && isfinite(c);
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Prints the result
//!
//! @param [in] nRoots   amount of roots
//! @param [in] x1       1st root
//! @param [in] x2       2nd root
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void Output(RootAmount nRoots, double x1, double x2){
    switch (nRoots)
    {
        case NO_ROOTS: printf ("No roots\n");
                break;
        case ONE_ROOT: printf ("x = %lg\n", x1);
                break;
        case TWO_ROOTS: printf ("x1 = %lg, x2 = %lg\n", x1, x2);
                break;
        case INF_ROOTS: printf ("Any number\n");
                break;
        default: printf ("Output(): ERROR: nRoots = %d\n", nRoots);
                break;
    }
}