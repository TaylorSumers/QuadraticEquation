#include <stdio.h>
#include <math.h>
#include <assert.h>
#define EPS 0.000001 // Точность сравнения с 0

enum EquationTypes{ 
    CONTRADICTION,  // a=0, b=0, c!=0 (противоречие)
    IDENTITY,       // a=0, b=0, c=0  (тождество)
    LINEAR,         // a=0, b!=0      (линейное)
    QUADRATIC       // a!=0           (квадратное)
};


//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if given real number is equal to 0
//!
//! @param [in] x   number for checking
//!
//! @return true - if number is not equal to zero
//!         false - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool IsZero(double x){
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
    printf("linear");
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
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void SolveSquare(double a, double b, double c, double* x1, double* x2){
    assert(x1);
    assert(x2);

    printf("square");
    double d = b*b - 4*a*c;
    if (IsZero(d))
    {
        *x1 = *x2 = -b / (2*a);
    }
    else
    {
        double sqrt_d = sqrt(d);
        *x1 = (-b - sqrt_d) / (2*a);
        *x2 = (-b + sqrt_d) / (2*a);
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
//! @return Type of equation
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
EquationTypes SolveEquation(double a, double b, double c, double* x1, double* x2) {
    assert(x1);
    assert(x2);

    EquationTypes equationType = GetEquationType(a, b, c);
    switch (equationType) {
        case LINEAR:
            SolveLinear(c, b, x1);
            break;
        case QUADRATIC:
            SolveSquare(a, b, c, x1, x2);
            break;
    }
    return equationType;
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Reads the coefficients of equation from console
//!
//! @param [in] a   Pointer to the a‐coefficient
//! @param [in] b   Pointer to the b-coefficient
//! @param [in] c   Pointer to the c-coefficient
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void Input(double* a, double* b, double* c){
    assert(a);
    assert(b);
    assert(c);

    printf("Enter a, b, c: ");
    scanf("%lg %lg %lg", a, b, c);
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
bool CheckInput(double a, double b, double c){
    return isfinite(a) && isfinite(b) && isfinite(c);
}

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Prints the result
//!
//! @param [in] equationType   type of equation
//! @param [in] x1             1st root
//! @param [in] x2             2nd root
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
void Output(EquationTypes equationType, double x1, double x2){
    switch (equationType)
    {
        case CONTRADICTION: printf ("No roots\n");
                break;
        case LINEAR: printf ("x = %lg\n", x1);
                break;
        case QUADRATIC: printf ("x1 = %lg, x2 = %lg\n", x1, x2);
                break;
        case IDENTITY: printf ("Any number\n");
                break;
        default: printf ("main(): ERROR: equationType = %d\n", equationType);
                break;
    }
}

int main(){
    printf("# Square equation solver\n",
           "(c) SUT, 2026 \n\n");
    
    double a = 0, b = 0, c = 0, x1 = 0, x2 = 0;
    Input(&a, &b, &c);
    if (!CheckInput(a, b, c)){
        printf("Введены некорректные значения коэффициентов");
    };

    EquationTypes equationType = SolveEquation(a, b, c, &x1, &x2);
    Output(equationType, x1, x2);
}
