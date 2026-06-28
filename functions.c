#include "functions.h"


double f3_m_f1(double x) {
    return f3(x) - f1(x);
}

double f2_m_f1(double x) {
    return f2(x) - f1(x);
}


double test_f4(double x) {
    return 2 * x * x - 1;
}

double test_f5(double x) {
    return 12 / x;
}

double test_f6(double x) {
    return 0.7 * x + 1;
}