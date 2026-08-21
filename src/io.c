#include "../include/io.h"
#include "../include/constants.h"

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

    printf("Enter a, b, c: ");
    return scanf("%lg %lg %lg", a, b, c);
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks the coefficients
//!
//! @param [in] a   a‐coefficient
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//!
//! @return true - if all the coefficients is finite numbers
//!         false - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool CheckInput(int inputCount, double a, double b, double c){
    return inputCount == 3 && isfinite(a) && isfinite(b) && isfinite(c);
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Prints the result
//!
//! @param [in] equationType   type of equation
//! @param [in] x1             1st root
//! @param [in] x2             2nd root
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void Output(int nRoots, double x1, double x2){
    switch (nRoots)
    {
        case 0: printf ("No roots\n");
                break;
        case 1: printf ("x = %lg\n", x1);
                break;
        case 2: printf ("x1 = %lg, x2 = %lg\n", x1, x2);
                break;
        case SS_INF_ROOTS: printf ("Any number\n");
                break;
        default: printf ("Output(): ERROR: nRoots = %d\n", nRoots);
                break;
    }
}