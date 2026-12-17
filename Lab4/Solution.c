#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define LOW  0.0    // нижня межа діапазону пошуку (включно) 
#define HIGH 5.0    // верхня межа діапазону пошуку (включно) 


static void skip_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void unexpected_eof(void)
{
    printf("\nПомилка: неочікуваний кінець введення.\n");
    exit(EXIT_FAILURE);
}

static void read_matrix(double a[][10], int n)
{
    int i, j, ok, rc;

    printf("Введіть матрицю %dx%d по рядках (дійсні числа, дробова частина - через крапку).\n", n, n);
    printf("Елементи головної діагоналі мають бути впорядковані за незбільшенням.\n");

    for (i = 0; i < n; i++) {
        do {
            ok = 1;
            printf("Рядок %d: ", i);
            for (j = 0; j < n; j++) {
                rc = scanf("%lf", &a[i][j]);
                if (rc == EOF)
                    unexpected_eof();
                if (rc != 1) {
                    ok = 0;
                    break;
                }
            }
            if (!ok) {
                skip_line();
                printf("Помилка введення. Повторіть рядок %d повністю.\n", i);
            }
        } while (!ok);
    }
}

static int read_size(void)
{
    int n, rc;
    for (;;) {
        printf("Введіть розмір матриці n (%d..%d): ", 7, 10);
        rc = scanf("%d", &n);
        if (rc == EOF)
            unexpected_eof();
        return n;
    }
}

static void print_matrix(double a[][10], int n)
{
    int i, j;

    printf("\n\nМатриця A[%d][%d] (елементи головної діагоналі - у квадратних дужках):\n\n", n, n);

    printf("     ");
    for (j = 0; j < n; j++)
        printf("%9d ", j);
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("%3d |", i);
        for (j = 0; j < n; j++) {
            if (i == j)
                printf(" [%7.2f]", a[i][j]);
            else
                printf("  %7.2f ", a[i][j]);
        }
        printf("\n");
    }
}

static int check_diagonal_order(double a[][10], int n)
{
    int k;
    for (k = 1; k < n; k++)
        if (a[k][k] > a[k - 1][k - 1])
            return k;
    return 0;
}

static int binary_search_leftmost(double a[][10], int n)
{
    int L = 0, R = n - 1, i, step = 0;
    double d;

    printf("\nХід двійкового пошуку з діапазону [%g, %g]:\n", LOW, HIGH);

    while (L < R) {
        i = (L + R) / 2;
        d = a[i][i];
        step++;
        printf("  Крок %d: L = %d, R = %d, i = (L+R)/2 = %d, A[%d][%d] = %g => ",
            step, L, R, i, i, i, d);

        if (d > HIGH) {
            L = i + 1;
            printf("більше за %g, L = i + 1 = %d\n", HIGH, L);
        }
        else if (d < LOW) {
            R = i;
            printf("менше за %g, R = i = %d\n", LOW, R);
        }
        else {
            R = i;
            printf("належить [%g, %g], пошук триває: R = i = %d\n", LOW, HIGH, R);
        }
    }

    printf("  L = R = %d => умова L < R не виконується, цикл завершено.\n", L);
    printf("  Перевірка: A[%d][%d] = %g\n", L, L, a[L][L]);

    if (a[L][L] >= LOW && a[L][L] <= HIGH)
        return L;
    return -1;
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    double a[10][10];
    int n, k, bad;

    n = read_size();
    read_matrix(a, n);
    print_matrix(a, n);

    printf("\nГоловна діагональ:");
    for (k = 0; k < n; k++)
        printf(" %g", a[k][k]);
    printf("\n");

    bad = check_diagonal_order(a, n);
    if (bad) {
        printf("\nПомилка: елементи головної діагоналі не впорядковані за незбільшенням:\n");
        printf("A[%d][%d] = %g > A[%d][%d] = %g.\n",
            bad, bad, a[bad][bad], bad - 1, bad - 1, a[bad - 1][bad - 1]);
        printf("Пошук не виконується: введіть матрицю з упорядкованою діагоналлю.\n");
        return EXIT_FAILURE;
    }

    k = binary_search_leftmost(a, n);

    if (k >= 0) {
        printf("\nРезультат: на головній діагоналі є число з діапазону [%g, %g].\n", LOW, HIGH);
        printf("Найлівіше з них: A[%d][%d] = %g (рядок %d, стовпець %d; нумерація з 0).\n",
            k, k, a[k][k], k, k);
    }
    else {
        printf("\nРезультат: на головній діагоналі немає чисел з діапазону [%g, %g].\n", LOW, HIGH);
    }

    return 0;
}
