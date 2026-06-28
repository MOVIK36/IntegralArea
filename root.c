#include "root.h"

int iterations_root_count = 0;

double root(afunc *f, afunc *g, double a, double b, double eps)
{
    iterations_root_count = 0;
    while (b - a > eps)
    {
        double c = (a + b) / 2.0;

        double F_a = f(a) - g(a);
        double F_c = f(c) - g(c);

        if (F_a * F_c <= 0) {
            b = c;  // если знаки разные, меняем [a; b] на [a; c]
        }
        else {
            a = c;  // а тут меняем [a; b] на [c; b]
        }
        ++iterations_root_count;
    }
    return (a + b) / 2.0;  // точка на отрезке [a; b]
}