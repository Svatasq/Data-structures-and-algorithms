#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define N 8  

#define ROW(k) (N - 1 - (k))

static void skip_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static void read_matrix(int a[N][N])
{
    int i, j, ok, rc;

    printf("Введіть матрицю %dx%d цілих чисел по рядках.\n", N, N);
    for (i = 0; i < N; i++) {
        do {
            ok = 1;
            printf("Рядок %d: ", i);
            for (j = 0; j < N; j++) {
                rc = scanf("%d", &a[i][j]);
                if (rc == EOF) {
                    printf("\nПомилка: неочікуваний кінець введення.\n");
                    exit(EXIT_FAILURE);
                }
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

static void print_matrix(int a[N][N], const char* title)
{
    int i, j;

    printf("\n%s (елементи побічної діагоналі - у квадратних дужках):\n\n", title);
    printf("     ");
    for (j = 0; j < N; j++)
        printf("%7d ", j);
    printf("\n");

    for (i = 0; i < N; i++) {
        printf("%3d |", i);
        for (j = 0; j < N; j++) {
            if (i + j == N - 1)
                printf(" [%5d]", a[i][j]);
            else
                printf("  %5d ", a[i][j]);
        }
        printf("\n");
    }
}

static void print_diagonal(int a[N][N], const char* title)
{
    int k;
    printf("%s:", title);
    for (k = 0; k < N; k++)
        printf(" %d", a[ROW(k)][k]);
    printf("\n");
}

static void selection_sort_antidiagonal(int a[N][N])
{
    int i, k, imax, tmp;

    printf("\nХід сортування методом вибору:\n");

    for (i = 0; i < N - 1; i++) {
        imax = i;
        for (k = i + 1; k < N; k++)
            if (a[ROW(k)][k] > a[ROW(imax)][imax])
                imax = k;

        printf("  Прохід %d: максимум серед елементів %d..%d - A[%d][%d] = %d; ",
            i + 1, i, N - 1, ROW(imax), imax, a[ROW(imax)][imax]);

        if (imax != i) {
            printf("обмін з A[%d][%d] = %d\n", ROW(i), i, a[ROW(i)][i]);
            tmp = a[ROW(i)][i];
            a[ROW(i)][i] = a[ROW(imax)][imax];
            a[ROW(imax)][imax] = tmp;
        }
        else {
            printf("елемент уже на своєму місці, обміну немає\n");
        }

        printf("           діагональ:");
        for (k = 0; k < N; k++)
            printf(k == i ? " |%d|" : " %d", a[ROW(k)][k]);
        printf("\n");
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    int a[N][N];

    read_matrix(a);

    print_matrix(a, "\nВхідна матриця");
    printf("\n");
    print_diagonal(a, "Побічна діагональ до сортування (від A[N-1][0] до A[0][N-1])");

    selection_sort_antidiagonal(a);

    print_matrix(a, "Матриця після сортування");
    printf("\n");
    print_diagonal(a, "Побічна діагональ після сортування (за незбільшенням)");

    return 0;
}
