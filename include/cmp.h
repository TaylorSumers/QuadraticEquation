#ifndef CMP_H
#define CMP_H

#include <math.h>
#include <stdbool.h>

#define EPS 1e-6 // Calculations precision

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if two double values are equal with defined precision
//!
//! @param [in] n1   1st value
//! @param [in] n2   2nd value
//!
//! @return true - if values are equal
//!         fakse - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool EqualTo(double n1, double n2);

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if double value is equal to zero with defined precision
//!
//! @param [in] x   value to check
//!
//! @return true - if x is equal to zero
//!         fakse - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool IsZero(double x);

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if first double value is greater than second with defined precision
//!
//! @param [in] n1   1st value
//! @param [in] n2   2nd value
//!
//! @return true - if n1 > n2
//!         fakse - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool GreaterThan(double n1, double n2);

//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
//! Checks if first double value is less than second with defined precision
//!
//! @param [in] n1   1st value
//! @param [in] n2   2nd value
//!
//! @return true - if n1 < n2
//!         fakse - otherwise
//‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐‐
bool LessThan(double n1, double n2);

#endif