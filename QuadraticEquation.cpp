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

bool IsZero(double x){
    return x < EPS;
}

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

void SolveLinear(double b, double c, double* x1){
    assert(x1);

    *x1 = -c / b;
}

void SolveSquare(double a, double b, double c, double* x1, double* x2){
    assert(x1);
    assert(x2);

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

EquationTypes SolveEquation(double a, double b, double c, double* x1, double* x2) {
    assert(x1);
    assert(x2);

    EquationTypes equationType = GetEquationType(a, b, c);
    switch (equationType) {
        case LINEAR:
            SolveLinear(c, b, x1);
        case QUADRATIC:
            SolveSquare(a, b, c, x1, x2);
    }
    return equationType;
}

void Input(double* a, double* b, double* c){
    assert(a);
    assert(b);
    assert(c);

    printf("Enter a, b, c: ");
    scanf("%lg %lg %lg", &a, &b, &c);
}

bool CheckInput(double a, double b, double c){
    return isfinite(a) && isfinite(b) && isfinite(c);
}

void Output(EquationTypes equationType, double x1, double x2){
    switch (equationType)
    {
        case CONTRADICTION: printf ("No roots\n");
                break;
        case LINEAR: printf ("x = %lg\n", x1);
                break;
        case QUADRATIC: printf ("x1 = %lg, x2 = %lg\n", x1, x2);
                break;
        case IDENTITY: printf ("Any number");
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
        printf("Введены некорректные коэффициентов");
    };

    EquationTypes equationType = SolveEquation(a, b, c, &x1, &x2);
    Output(equationType, x1, x2);
}
