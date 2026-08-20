#include <stdbool.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>

#include "../include/equation_solving.h"
#include "../include/constants.h"



//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if given real number is equal to 0
//!
//! @param [in] x   number for checking
//!
//! @return true - if number is equal to zero
//!         false - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool IsZero(double x) {
    return fabs(x) < EPS;
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Determines a type of equation ax2 + bx + c = 0
//!
//! @param [in] a   a‐coefficient
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//!
//! @return Type of equation
//! @note Possible equation types: CONTRADICTION 
//! (a=0, b=0, c!=0), IDENTITY (a=0, b=0, c=0),
//! LINEAR (a=0, b!=0), QUADRATIC (a!=0)
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
EquationTypes GetEquationType(double a, double b, double c){
    if (IsZero(a))
    {
        if (IsZero(b))
        {
            return (IsZero(c)) ? IDENTITY : CONTRADICTION;
        }
        else /* if (b != 0) */
        {
            return LINEAR;
        }
    }
    else /* if (a != 0) */
    {
        return QUADRATIC;
    }
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Solves a linear equation bx + c = 0
//!
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//! @param [out] x1 Pointer to the 1st root
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void SolveLinear(double b, double c, double* x1){
    assert(x1);
    *x1 = -c / b;
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Solves a quadratic equation ax2 + bx + c = 0 (with non-zero a-coefficient)
//!
//! @param [in] a   a‐coefficient
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//! @param [out] x1 Pointer to the 1st root
//! @param [out] x2 Pointer to the 2nd root
//! 
//! @return Number of roots
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
int SolveSquare(double a, double b, double c, double* x1, double* x2){
    assert(x1);
    assert(x2);

    double d = b*b - 4*a*c;
    if (IsZero(d))
    {
        *x1 = *x2 = -b / (2*a);
        return 1;
    }
    else if (d < 0) {
        return 0;
    }
    else
    {
        double sqrt_d = sqrt(d);
        *x1 = (-b - sqrt_d) / (2*a);
        *x2 = (-b + sqrt_d) / (2*a);
        return 2;
    }
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Solves an equation ax2 + bx + c = 0
//!
//! @param [in] a   a‐coefficient
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//! @param [out] x1 Pointer to the 1st root
//! @param [out] x2 Pointer to the 2nd root
//!
//! @return Number of roots
//!
//! @note In case of infinite number of roots,
//! returns SS_INF_ROOTS
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
int SolveEquation(double a, double b, double c, double* x1, double* x2) {
    assert(x1);
    assert(x2);

    EquationTypes equationType = GetEquationType(a, b, c);
    switch (equationType) {
        case LINEAR:
            SolveLinear(b, c, x1);  
            return 1;
        case QUADRATIC:
            return SolveSquare(a, b, c, x1, x2);
        case CONTRADICTION:
            return 0;
        case IDENTITY:
            return SS_INF_ROOTS;
    }
}
