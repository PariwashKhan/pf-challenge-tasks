#include <stdio.h>
#include <math.h>

void swap(int *x, int *y);
void sort3(int *a, int *b, int *c);
void normalizeTime(int *h, int *m, int *s);
int floorDivMod(int a, int b, int *q, int *r);
void toPolar(double x, double y, double *r, double *deg);
void showRow(int a, int b);

int main(void)
{
    int x = 42, y = -7, z = 19;
    sort3(&x, &y, &z);
    printf("sorted: %d %d %d\n", x, y, z);

    int h = 1, m = 125, s = 3725;
    normalizeTime(&h, &m, &s);
    printf("1:125:3725 -> %02d:%02d:%02d\n", h, m, s);

    printf("  a   b | C /  C %% |  q   r\n");
    showRow(7, 2);
    showRow(-7, 2);
    showRow(7, -2);
    showRow(-7, -2);
    showRow(5, 0);

    double r, deg;
    toPolar(-1, 1, &r, &deg);
    printf("(-1, 1) -> r = %.4f, angle = %.1f degrees\n", r, deg);
    toPolar(0, -2, &r, &deg);
    printf("(0, -2) -> r = %.4f, angle = %.1f degrees\n", r, deg);
    return 0;
}

void swap(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

void sort3(int *a, int *b, int *c)
{
    if (*a > *b) swap(a, b);
    if (*b > *c) swap(b, c);
    if (*a > *b) swap(a, b);
}

void normalizeTime(int *h, int *m, int *s)
{
    *m += *s / 60;
    *s %= 60;
    *h += *m / 60;
    *m %= 60;
    *h %= 24;
}

int floorDivMod(int a, int b, int *q, int *r)
{
    if (b == 0)
        return 0;
    int quot = a / b;
    int rem = a % b;
    if (rem != 0 && (rem < 0) != (b < 0)) {
        quot--;
        rem += b;
    }
    *q = quot;
    *r = rem;
    return 1;
}

void toPolar(double x, double y, double *r, double *deg)
{
    double pi = acos(-1.0);
    *r = sqrt(x * x + y * y);
    *deg = atan2(y, x) * 180 / pi;
    if (*deg < 0)
        *deg += 360;
}

void showRow(int a, int b)
{
    int q, r;
    if (floorDivMod(a, b, &q, &r))
        printf("%3d %3d | %3d %3d | %3d %3d\n", a, b, a / b, a % b, q, r);
    else
        printf("%3d %3d | division by zero refused\n", a, b);
}
