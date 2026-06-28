#ifndef INTEGRALAREA_ROOT_H
#define INTEGRALAREA_ROOT_H

#include "functions.h"

double root(afunc *f, afunc *g, double a, double b, double eps);
extern int iterations_root_count;

#endif //INTEGRALAREA_ROOT_H