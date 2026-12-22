#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

double f(double x) {
    return 3.0 * x * x * x - 21.0 * x + 2.0;
}

double bisection(double (*func)(double), double a, double b, double eps, int *iter) {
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

void plot_graph(double a, double b) {
    FILE *gp = popen("gnuplot -persistent", "w");
    if (!gp) {
        printf("Не удалось запустить gnuplot.\n");
        return;
    }
    fprintf(gp, "set terminal pngcairo\n");
    fprintf(gp, "set output 'graph2.png'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "plot [%f:%f] 3*x**3-21*x+2 with lines\n", a, b);
    pclose(gp);
    printf("График сохранён в graph2.png\n");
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

    int n = 1000;
    double step = (b - a) / n;
    double x0 = a;
    double x1 = a + step;
    int root_count = 0;
    int iter;

    printf("Найденные корни:\n");
    while (x1 <= b) {
        if (f(x0) * f(x1) <= 0) {
            double root = bisection(f, x0, x1, eps, &iter);
            printf("Корень %d: %.10f (итераций: %d)\n", ++root_count, root, iter);
        }
        x0 = x1;
        x1 += step;
    }

    if (root_count == 0) {
        printf("Корней не найдено.\n");
    }

    char ans;
    printf("Построить график? (y/n): ");
    fflush(stdout);
    scanf(" %c", &ans);
    if (ans == 'y' || ans == 'Y') {
        plot_graph(a, b);
    }
    return 0;
}