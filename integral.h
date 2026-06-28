#ifndef INTEGRALAREA_INTEGRAL_H
#define INTEGRALAREA_INTEGRAL_H

#include "functions.h"

double integral(afunc *f, double a, double b, double eps);
double n_integral(afunc *f, double a, double b, int n);

#endif //INTEGRALAREA_INTEGRAL_H