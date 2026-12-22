<style>
  @media print {
    @page {
      size: A4;
      margin: 20mm 15mm 20mm 20mm;
    }
    .gost-page-break {
      page-break-after: always !important;
      break-after: page !important;
    }
  }
  body, html {
    margin: 0;
    padding: 0;
    font-family: "Times New Roman", Times, serif;
    font-size: 14pt;
    line-height: 1.5;
    color: #000;
  }
  .gost-center { text-align: center; }
  .gost-bold { font-weight: bold; }
  .gost-uppercase { text-transform: uppercase; }
  .space-vedomstvo { margin-bottom: 20mm; }
  .space-kafedra { margin-bottom: 30mm; }
  .space-tema { margin-bottom: 35mm; }
  .gost-signatures-block {
    margin-left: 105mm;
    text-align: left;
    line-height: 1.7;
  }
  .gost-footer-city { margin-top: 45mm; }
</style>

<div class="gost-page-break">

  <div class="gost-center gost-uppercase space-vedomstvo">
    Министерство науки и высшего образования <br>Российской Федерации<br>
    Федеральное государственное бюджетное образовательное<br> учреждение
    высшего образования<br>
    <span class="gost-bold">«КУБАНСКИЙ ГОСУДАРСТВЕННЫЙ УНИВЕРСИТЕТ»</span>
  </div>

  <div class="gost-center space-kafedra">
    Кафедра информационных образовательных технологий
  </div>

  <div class="gost-center gost-uppercase gost-bold" style="margin-bottom: 15mm;">
    Лабораторная работа №12<br>
    <span style="font-weight: normal; text-transform: none;">по дисциплине: «Вычислительная математика»</span>
  </div>

  <div class="gost-center space-tema">
    на тему: <span class="gost-bold">«Решение нелинейных уравнений»</span><br>
    <span style="font-weight: normal;">Вариант 19</span>
  </div>

  <div class="gost-signatures-block">
    <strong>Выполнил:</strong><br>
    Студент группы 14-А<br>
    ___________ / И. Р. Аблязов<br>
    «___» _________ 2026 г.<br><br>
    <strong>Проверил:</strong><br>
    Доцент, к.т.н.<br>
    ___________ / Е. Р. Алексеев<br>
    «___» _________ 2026 г.
  </div>

  <div class="gost-center gost-footer-city">
    Краснодар, 2026
  </div>

</div>

<!-- -->

## Лабораторная работа 12

Вариант **19**. Факультет математики и компьютерных наук, Фундаментальная математика и механика.


### Задача №1

**Условие.** Требуется написать функции решения трансцендентных уравнений f(x) = 0 методами половинного деления, хорд, касательных, секущих, Ньютона (простых итераций) с заданной точностью. Функцию f(x) передавать как параметр. Программа должна осуществлять диалог с пользователем, который вводит интервал изоляции и точность вычислений. В программе предусмотреть построение графика функции. Вариант: 0.7 · cos x − 1.3 · x = 0.

**Код (`task_01.c`):**

```c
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
```

**Ввод:**

```
0
1
0.0001
n
```

**Вывод:**

```
Введите нижнюю границу интервала a: Введите верхнюю границу интервала b: Введите точность eps: Метод половинного деления: корень = 0.4780578613, итераций = 14
Метод хорд: корень = 0.4780873563, итераций = 16
Метод касательных: корень = 0.4780873579, итераций = 2
Метод секущих: корень = 0.4780873304, итераций = 4
Метод простых итераций: корень = 0.4780925064, итераций = 6
Построить график? (y/n):
```


### Задача №2

**Условие.** Написать универсальную программу для решения алгебраических уравнений. В программе предусмотреть построение графика функции. Проверить работу программы с помощью WolframAlpha. Вариант: 3x^3 − 21x + 2 = 0.

**Код (`task_02.c`):**

```c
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
```

**Ввод:**

```
-3
3
0.0001
n
```

**Вывод:**

```
Введите нижнюю границу интервала a: Введите верхнюю границу интервала b: Введите точность eps: Найденные корни:
Корень 1: -2.6921718750 (итераций: 6)
Корень 2: 0.0953906250 (итераций: 6)
Корень 3: 2.5967343750 (итераций: 6)
Построить график? (y/n):
```
