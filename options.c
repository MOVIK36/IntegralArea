#include <stdio.h>
#include <math.h>

#include "functions.h"
#include "root.h"
#include "integral.h"
#include "options.h"


void print_help(void) {
    printf("Options:\n");
    printf("    ./integral\n");
    printf("    ./integral -h\n");
    printf("    ./integral -r\n");
    printf("    ./integral -i\n");
    printf("    ./integral -R F1:F2:A:B:E:R\n");
    printf("    ./integral -I F:A:B:E:R\n");
}

void print_roots(void) {
    double eps = 1e-6;

    printf("f1 and f3: %.10lf\n", root(f1, f3, -3.0, -2.0, eps));
    printf("f2 and f3: %.10lf\n", root(f2, f3, -0.6, -0.4, eps));
    printf("f1 and f2: %.10lf\n", root(f1, f2, 1.0, 2.0, eps));
}

void print_iterations(void) {
    double eps = 1e-6;

    root(f1, f3, -3.0, -2.0, eps);
    printf("iterations on f1 and f3: %d\n", iterations_root_count);

    root(f2, f3, -0.6, -0.4, eps);
    printf("iterations on f2 and f3: %d\n", iterations_root_count);

    root(f1, f2, 1.0, 2.0, eps);
    printf("iterations on f1 and f2: %d\n", iterations_root_count);
}

void test_root(const char *arg) {
    int f1n;
    int f2n;
    double a;
    double b;
    double eps;
    double res;

    if ((sscanf(arg, "%d:%d:%lf:%lf:%lf:%lf",
        &f1n, &f2n, &a, &b, &eps, &res)) != 6) {
        fprintf(stderr, "Wrong format for -R\n");
        return;
    }

    if (f1n < 1 || f1n > 6 || f2n < 1 || f2n > 6) {
        fprintf(stderr, "Function number must be from 1 to 6\n");
        return;
    }

    afunc *funcs[] = {f1, f2, f3, test_f4, test_f5, test_f6};

    double result = root(funcs[f1n - 1], funcs[f2n - 1], a, b, eps);

    double err_abs = fabs(result - res);
    double err_rel = err_abs / fabs(res);

    printf("%lf %lf %lf\n", result, err_abs, err_rel);
}



void test_integral(const char *arg) {
    int fn;
    double a;
    double b;
    double eps;
    double res;

    if ((sscanf(arg, "%d:%lf:%lf:%lf:%lf",
        &fn, &a, &b, &eps, &res)) != 5) {
        fprintf(stderr, "Wrong format for -I\n");
        return;
        }

    if (fn < 1 || fn > 6) {
        fprintf(stderr, "Function number must be from 1 to 6\n");
        return;
    }

    afunc *funcs[] = {f1, f2, f3, test_f4, test_f5, test_f6};

    double result = integral(funcs[fn - 1], a, b, eps);

    double err_abs = fabs(result - res);
    double err_rel = err_abs / fabs(res);

    printf("%lf %lf %lf\n", result, err_abs, err_rel);
}