#include <stdio.h>
#include <math.h>
#include <windows.h>

typedef double (*SeriesStepFn)(double x, int idx, double prev);
typedef double (*ExactMathFn)(double x);

// sin(x) = x - x^3/3! + x^5/5! - ...
double step_sin(double x, int idx, double prev) {
    if (idx == 0) {
        return x;
    }
    return -prev * x * x / ((2.0 * idx) * (2.0 * idx + 1.0));
}

// cos(x) = 1 - x^2/2! + x^4/4! - ...
double step_cos(double x, int idx, double prev) {
    if (idx == 0) {
        return 1.0;
    }
    return -prev * x * x / ((2.0 * idx - 1.0) * (2.0 * idx));
}

// exp(x) = 1 + x + x^2/2! + x^3/3! + ...
double step_exp(double x, int idx, double prev) {
    if (idx == 0) {
        return 1.0;
    }
    return prev * x / (double)idx;
}

// sh(x) = x + x^3/3! + x^5/5! + ...
double step_sh(double x, int idx, double prev) {
    if (idx == 0) {
        return x;
    }
    return prev * x * x / ((2.0 * idx) * (2.0 * idx + 1.0));
}

// Ввод целого числа
int read_int_in_range(const char *text, int min_val, int max_val) {
    int value = 0;
    while (1) {
        printf("%s", text);
        scanf_s("%d", &value);
        if (value < min_val || value > max_val) {
            printf("Ошибка: число должно быть от %d до %d.\n", min_val, max_val);
            continue;
        }
        return value;
    }
}

// Ввод вещественного числа
double read_double_value(const char *text, int check_min, double min_val) {
    double value = 0.0;
    while (1) {
        printf("%s", text);
        scanf_s("%lf", &value);
        if (check_min && value < min_val) {
            printf("Ошибка: значение должно быть не меньше %f.\n", min_val);
            continue;
        }
        return value;
    }
}

// Выбор функции
void select_function(int func_id, SeriesStepFn *out_step, ExactMathFn *out_exact) {
    switch (func_id) {
    case 1:
        *out_step = step_sin;
        *out_exact = sin;
        break;
    case 2:
        *out_step = step_cos;
        *out_exact = cos;
        break;
    case 3:
        *out_step = step_exp;
        *out_exact = exp;
        break;
    case 4:
        *out_step = step_sh;
        *out_exact = sinh;
        break;
    }
}

// Режим 1: однократный расчет до достижения точности eps или до исчерпания лимита max_terms
void run_single_mode(SeriesStepFn step_fn, ExactMathFn exact_fn, double x) {
    double eps;
    int max_terms;
    double exact_val;
    double approx = 0.0;
    double term = 0.0;
    int terms_done = 0;

    eps = read_double_value("Введите точность вычисления (от 0.000001): ", 1, 0.000001);
    max_terms = read_int_in_range("Введите число элементов ряда N (от 1 до 1000): ", 1, 1000);

    exact_val = exact_fn(x);

    for (int idx = 0; idx < max_terms; idx++) {
        term = step_fn(x, idx, term);
        approx += term;
        terms_done = idx + 1;

        if (fabs(approx - exact_val) < eps) {
            break;
        }
    }

    printf("\nЭталонное значение: %.15f\n", exact_val);
    printf("Вычисленная оценка: %.15f\n", approx);
    printf("Разница с эталоном: %.15e\n", fabs(approx - exact_val));
    printf("Вычислено слагаемых: %d\n", terms_done);
}

// Режим 2: серийный эксперимент для числа слагаемых от 1 до NMax
void run_series_mode(SeriesStepFn step_fn, ExactMathFn exact_fn, double x) {
    int NMax;
    double exact_val;
    double approx = 0.0;
    double term = 0.0;

    NMax = read_int_in_range("Введите число экспериментов (от 1 до 25): ", 1, 25);
    exact_val = exact_fn(x);

    printf("\nЭталонное значение: %.15f\n\n", exact_val);
    printf("Слагаемых\tОценка\t\t\tРазница\n");

    for (int i = 1; i <= NMax; i++) {
        term = step_fn(x, i - 1, term);
        approx += term;
        printf("%d\t\t%.15f\t%.15e\n", i, approx, fabs(approx - exact_val));
    }
}

int main() {
    int mode;
    int func_id;
    double x;
    SeriesStepFn step_fn = NULL;
    ExactMathFn exact_fn = NULL;

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    while (1) {
        printf("\nВыберите режим работы:\n");
        printf("1. Однократный расчет функции в заданной точке.\n");
        printf("2. Серийный эксперимент.\n");
        printf("0. Выход\n");
        mode = read_int_in_range("Режим: ", 0, 2);

        if (mode == 0) {
            break;
        }

        printf("\nВыберите функцию:\n");
        printf("1. sin(x)\n");
        printf("2. cos(x)\n");
        printf("3. exp(x)\n");
        printf("4. sh(x)\n");
        func_id = read_int_in_range("Функция: ", 1, 4);
        select_function(func_id, &step_fn, &exact_fn);

        x = read_double_value("Введите точку x (для sin и cos в радианах): ", 0, 0.0);

        if (mode == 1) {
            run_single_mode(step_fn, exact_fn, x);
        }
        else {
            run_series_mode(step_fn, exact_fn, x);
        }
    }
    return 0;
}