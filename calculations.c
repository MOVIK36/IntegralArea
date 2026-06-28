// файл, в котором велись подсчеты точек пересечения графиков
// в конце выводы о том, как выглядит искомая область поиска площади

#include <stdio.h>

#include "functions.h"
#include "root.h"



// FUNCTION FOR SEARCHING INTERVALS FOR X SOLUTIONS
int print_intervals(void)
{
    for (double x = -7.0; x <= 7.0; x += 0.2)
    {
        double d12 = f1(x) - f2(x);
        double d23 = f2(x) - f3(x);
        double d13 = f1(x) - f3(x);

        printf("x: %6.2lf  d12: %12.6lf  d23: %12.6lf  d13: %12.6lf\n", x, d12, d23, d13);
    }

    return 0;
}
// RESULT
// d13 [-3.0; -2.0] +-
// d23l [-0.6; -0.4] +-
// d12 [1.0; 2.0] -+
// d23r [4.0; 5.0] +-



// FUNCTION SEARCH X SOLUTION
int print_x_on_intervals(void) {
    double eps = 1e-6;

    double x13 = root(f1, f3, -3.0, -2.0, eps);
    double x23l = root(f2, f3, -0.6, -0.4, eps);
    double x12 = root(f1, f2, 1.0, 2.0, eps);
    double x23r = root(f2, f3, 4.0, 5.0, eps);


    // PRINT X
    printf("x13 = %.10lf\n", x13);
    printf("x23l = %.10lf\n", x23l);
    printf("x12 = %.10lf\n", x12);
    printf("x23r = %.10lf\n\n\n", x23r);


    // CHECK WHO IS GREATER (1)
    double points[] = {(x13 + x23l) / 2, (x23l + x12) / 2};
    printf("(x13 + x23l) / 2:   f1 = %.10lf  f2 = %.10lf  f3 = %.10lf\n", f1(points[0]), f2(points[0]), f3(points[0]));
    printf("(x23l + x12) / 2:   f1 = %.10lf  f2 = %.10lf  f3 = %.10lf\n", f1(points[1]), f2(points[1]), f3(points[1]));


    return 0;
}
// RESULT
// x13 = -2.3905367851
// x23l = -0.5495098114
// x12 = 1.2517580986
// x23r = 4.5495095253


// int main(void) {
//     // print_intervals();
//     // print_x_on_intervals();
//     return 0;
// }


// CONCLUSION

// x13 < x23l < x12 < x23
// Between x13 and x23l: area in f3 > f1  ((1) CHECKER and GRAPHIC shows it)
// Between x23l and x12: area in f2 > f1 ((1) CHECKER and GRAPHIC shows it)
// Between x12 and x23r: no area because on the left no graphic - its x = x12 !!!

// So S formula:
// (integr(x13_x23l) from f3 - f1) + (interg(x23l_x12) from f2 - f1)