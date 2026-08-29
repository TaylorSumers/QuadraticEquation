#ifndef EQUATION_SOLVING_H
#define EQUATION_SOLVING_H

typedef enum RootAmount{
    NO_ROOTS,
    ONE_ROOT,
    TWO_ROOTS,
    INF_ROOTS,
    SOLVE_ERROR, // Ошибка вычисления количества корней
} RootAmount;

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Solves an equation ax2 + bx + c = 0
//!
//! @param [in] a   a‐coefficient
//! @param [in] b   b-coefficient
//! @param [in] c   c-coefficient
//! @param [out] x1 Pointer to the 1st root
//! @param [out] x2 Pointer to the 2nd root
//!
//! @return Amount of roots (value of enum RootAmount)
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
RootAmount SolveEquation(double a, double b, double c, double* x1, double* x2);

#endif