#include <stdio.h>
#include <math.h>

double mySqrt(double a, int *iters);
double myCbrt(double a, int *iters);
double f(double x);
double bisect(double lo, double hi, double tol, int *iters);
void row(double a);

int main(void)
{
    int it;

    printf("%-8s%-21s%-21s%-10s%s\n", "a", "mySqrt(a)", "sqrt(a)", "error", "iters");
    row(2);
    row(10);
    row(0.0001);
    row(1e10);

    double c = myCbrt(-27, &it);
    printf("myCbrt(-27) = %.12f in %d iterations (cbrt: %.12f)\n", c, it, cbrt(-27));

    double root = bisect(2, 3, 1e-10, &it);
    printf("Root of x^3 - 2x - 5 on [2, 3]: %.10f after %d halvings, f(root) = %.2e\n",
           root, it, f(root));
    return 0;
}

void row(double a)
{
    int it;
    double mine = mySqrt(a, &it);
    printf("%-8g%-21.12f%-21.12f%-10.2e%d\n", a, mine, sqrt(a), fabs(mine - sqrt(a)), it);
}

double mySqrt(double a, int *iters)
{
    *iters = 0;
    if (a < 0) return NAN;
    if (a == 0) return 0;
    double x = a, next;
    for (;;) {
        next = (x + a / x) / 2;
        (*iters)++;
        if (fabs(next - x) <= 1e-15 * fabs(next) || *iters >= 1000)
            break;
        x = next;
    }
    return next;
}

double myCbrt(double a, int *iters)
{
    *iters = 0;
    if (a == 0) return 0;
    double x = a, next;
    for (;;) {
        next = (2 * x + a / (x * x)) / 3;
        (*iters)++;
        if (fabs(next - x) <= 1e-15 * fabs(next) || *iters >= 1000)
            break;
        x = next;
    }
    return next;
}

double f(double x)
{
    return x * x * x - 2 * x - 5;
}

double bisect(double lo, double hi, double tol, int *iters)
{
    *iters = 0;
    while (hi - lo > tol) {
        double mid = lo + (hi - lo) / 2;
        if (f(lo) * f(mid) <= 0)
            hi = mid;
        else
            lo = mid;
        (*iters)++;
    }
    return lo + (hi - lo) / 2;
}
