#include "integral.h"

#include <math.h>
#include <stdbool.h>

double n_integral(afunc *f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sumF = 0.0;

    for (int i = 0; i < n; ++i) {
        sumF += f(a + (i + 0.5) * h);
    }

    return h * sumF;
}


double integral(afunc *f, double a, double b, double eps)
{
    int n = 10;

    double In = n_integral(f, a, b, n);

    while (true) {
        n *= 2;

        double I2n = n_integral(f, a, b, n);

        // / 3.0 т.к. p = 1/3
        if (fabs(In - I2n) / 3.0 < eps) {
            return I2n;
        }

        In = I2n;
    }
}
