#include <stdio.h>
#include <math.h>
#include <string.h>

#include "root.h"
#include "integral.h"
#include "functions.h"
#include "options.h"


int main(int argc, char *argv[]) {
    if (argc == 1) {
        double eps = 1e-6;

        double x13 = root(f1, f3, -3.0, -2.0, eps);
        double x23l = root(f2, f3, -0.6, -0.4, eps);
        double x12 = root(f1, f2, 1.0, 2.0, eps);

        double area = integral(f3_m_f1, x13, x23l, eps) + integral(f2_m_f1, x23l, x12, eps);

        printf("Area = %.10lf\n", area);

        return 0;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_help();
        return 0;
    }

    if (strcmp(argv[1], "-r") == 0 || strcmp(argv[1], "--root") == 0) {
        print_roots();
        return 0;
    }

    if (strcmp(argv[1], "-i") == 0 || strcmp(argv[1], "--iterations") == 0) {
        print_iterations();
        return 0;
    }

    if ((strcmp(argv[1], "-R") == 0 || strcmp(argv[1], "--test-root") == 0) && argc >= 3 ) {
        test_root(argv[2]);
        return 0;
    }

    if ((strcmp(argv[1], "-I") == 0 || strcmp(argv[1], "--test-integral") == 0) && argc >= 3) {
        test_integral(argv[2]);
        return 0;
    }

    fprintf(stderr, "Unknown option\n");
    return 1;
}