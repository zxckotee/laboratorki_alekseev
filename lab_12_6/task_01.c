#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

double f(double x) {
    return 0.7 * cos(x) - 1.3 * x;
}

double df(double x) {
    return -0.7 * sin(x) - 1.3;
}

double phi(double x) {
    return 0.7 * cos(x) / 1.3;
}

double polovinnoe(double (*func)(double), double a, double b, double eps, int *iter) {
    double c;
    *iter = 0;
    while (fabs(b - a) > eps) {
        c = (a + b) / 2.0;
        if (func(a) * func(c) <= 0) {
            b = c;
        } else {
            a = c;
        }
        (*iter)++;
    }
    return (a + b) / 2.0;
}

double hord(double (*func)(double), double a, double b, double eps, int *iter) {
    double c;
    *iter = 0;
    while (fabs(b - a) > eps) {
        c = (func(a) * b - func(b) * a) / (func(a) - func(b));
        if (func(a) * func(c) <= 0) {
            b = c;
        } else {
            a = c;
        }
        (*iter)++;
    }
    return c;
}

double kasat(double (*func)(double), double (*dfunc)(double), double x0, double eps, int *iter) {
    double x = x0;
    *iter = 0;
    while (fabs(func(x)) > eps) {
        x = x - func(x) / dfunc(x);
        (*iter)++;
    }
    return x;
}

double sekushie(double (*func)(double), double x0, double x1, double eps, int *iter) {
    double x2;
    *iter = 0;
    while (fabs(x1 - x0) > eps) {
        x2 = x1 - func(x1) * (x1 - x0) / (func(x1) - func(x0));
        x0 = x1;
        x1 = x2;
        (*iter)++;
    }
    return x1;
}

double prostie(double (*phi_func)(double), double x0, double eps, int *iter) {
    double x1 = phi_func(x0);
    *iter = 1;
    while (fabs(x1 - x0) > eps) {
        x0 = x1;
        x1 = phi_func(x0);
        (*iter)++;
    }
    return x1;
}

void plot_graph() {
    FILE *gp = popen("gnuplot -persistent", "w");
    if (!gp) {
        printf("Не удалось запустить gnuplot.\n");
        return;
    }
    fprintf(gp, "set terminal pngcairo\n");
    fprintf(gp, "set output 'graph1.png'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "plot [-2:2] 0.7*cos(x)-1.3*x with lines\n");
    pclose(gp);
    printf("График сохранён в graph1.png\n");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    double a, b, eps;
    printf("Введите нижнюю границу интервала a: ");
    fflush(stdout);
    scanf("%lf", &a);
    printf("Введите верхнюю границу интервала b: ");
    fflush(stdout);
    scanf("%lf", &b);
    printf("Введите точность eps: ");
    fflush(stdout);
    scanf("%lf", &eps);

    int iter;
    double root;

    root = polovinnoe(f, a, b, eps, &iter);
    printf("Метод половинного деления: корень = %.10f, итераций = %d\n", root, iter);

    root = hord(f, a, b, eps, &iter);
    printf("Метод хорд: корень = %.10f, итераций = %d\n", root, iter);

    root = kasat(f, df, (a + b) / 2.0, eps, &iter);
    printf("Метод касательных: корень = %.10f, итераций = %d\n", root, iter);

    root = sekushie(f, a, b, eps, &iter);
    printf("Метод секущих: корень = %.10f, итераций = %d\n", root, iter);

    root = prostie(phi, (a + b) / 2.0, eps, &iter);
    printf("Метод простых итераций: корень = %.10f, итераций = %d\n", root, iter);

    char ans;
    printf("Построить график? (y/n): ");
    fflush(stdout);
    scanf(" %c", &ans);
    if (ans == 'y' || ans == 'Y') {
        plot_graph();
    }
    return 0;
}