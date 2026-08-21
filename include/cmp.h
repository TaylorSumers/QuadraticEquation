#ifndef CMP_H
#define CMP_H

#include <math.h>
#define EPS 1e-6

static inline bool EqualTo(double n1, double n2) {
    return fabs(n1 - n2) <= EPS;
}

static inline bool IsZero(double x) {
    return EqualTo(x, 0);
}

static inline bool GreaterThan(double n1, double n2){
    return n1 - n2 > EPS;
}

static inline bool LessThan(double n1, double n2){
    return n1 - n2 < -EPS;
}

#endif