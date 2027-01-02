#include <stdio.h>

long long gcd(long long a, long long b);
long long lcm(long long a, long long b);
int isPrime(long long n);
void printFactorization(long long n);
long long eulerPhi(long long n);
long long sumOfDivisors(long long n, int *count);
int goldbach(int n, int *p, int *q);

int main(void)
{
    long long a, b;
    printf("Two numbers: ");
    scanf("%lld %lld", &a, &b);
    if (a < 1 || b < 1) {
        printf("Numbers must be positive.\n");
        return 1;
    }

    printf("gcd(%lld, %lld) = %lld, lcm = %lld\n", a, b, gcd(a, b), lcm(a, b));
    printFactorization(a);
    printFactorization(b);

    int count;
    long long sum = sumOfDivisors(a, &count);
    printf("%lld has %d divisors, their sum is %lld, phi(%lld) = %lld\n",
           a, count, sum, a, eulerPhi(a));

    printf("Perfect numbers below 10000:");
    for (int n = 2; n < 10000; n++) {
        int c;
        if (sumOfDivisors(n, &c) - n == n)
            printf(" %d", n);
    }
    printf("\n");

    printf("Goldbach:");
    for (int n = 90; n <= 100; n += 2) {
        int p, q;
        if (goldbach(n, &p, &q))
            printf(" %d=%d+%d", n, p, q);
    }
    printf("\n");
    return 0;
}

long long gcd(long long a, long long b)
{
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long lcm(long long a, long long b)
{
    return a / gcd(a, b) * b;
}

int isPrime(long long n)
{
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (long long d = 3; d <= n / d; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

void printFactorization(long long n)
{
    printf("%lld = ", n);
    if (n == 1) {
        printf("1\n");
        return;
    }
    int first = 1;
    for (long long p = 2; p <= n / p; p++) {
        int e = 0;
        while (n % p == 0) {
            n /= p;
            e++;
        }
        if (e > 0) {
            if (!first) printf(" x ");
            printf("%lld", p);
            if (e > 1) printf("^%d", e);
            first = 0;
        }
    }
    if (n > 1) {
        if (!first) printf(" x ");
        printf("%lld", n);
    }
    printf("\n");
}

long long eulerPhi(long long n)
{
    long long result = n;
    for (long long p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            while (n % p == 0)
                n /= p;
            result -= result / p;
        }
    }
    if (n > 1)
        result -= result / n;
    return result;
}

long long sumOfDivisors(long long n, int *count)
{
    long long sum = 0;
    *count = 0;
    for (long long d = 1; d <= n / d; d++) {
        if (n % d == 0) {
            sum += d;
            (*count)++;
            if (d != n / d) {
                sum += n / d;
                (*count)++;
            }
        }
    }
    return sum;
}

int goldbach(int n, int *p, int *q)
{
    for (int i = 2; i <= n / 2; i++) {
        if (isPrime(i) && isPrime(n - i)) {
            *p = i;
            *q = n - i;
            return 1;
        }
    }
    return 0;
}
