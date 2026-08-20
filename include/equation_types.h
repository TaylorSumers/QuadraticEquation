#ifndef EQUATION_TYPES_H
#define EQUATION_TYPES_H

typedef enum EquationTypes{ 
    CONTRADICTION,  // a=0, b=0, c!=0 (противоречие)
    IDENTITY,       // a=0, b=0, c=0  (тождество)
    LINEAR,         // a=0, b!=0      (линейное)
    QUADRATIC       // a!=0           (квадратное)
} EquationTypes;

#endif