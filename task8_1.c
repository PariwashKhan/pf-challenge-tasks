#include <stdio.h>

#define MAXD 2600

int factorial(int n, int d[]);

int main(void)
{
    static int d[MAXD];
    int n;
    printf("n (0-1000): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 1000) {
        printf("Invalid n.\n");
        return 1;
    }

    int len = factorial(n, d);
    int sum = 0, zeros = 0;
    for (int i = 0; i < len; i++)
        sum += d[i];
    while (zeros < len && d[zeros] == 0)
        zeros++;

    printf("%d! has %d digits, digit sum %d, %d trailing zeros\n", n, len, sum, zeros);

    if (len <= 200) {
        printf("%d! =\n", n);
        for (int i = len - 1, col = 1; i >= 0; i--, col++) {
            printf("%d", d[i]);
            if (col % 84 == 0 || i == 0)
                printf("\n");
        }
    } else {
        printf("First 20 digits: ");
        for (int i = len - 1; i >= len - 20; i--)
            printf("%d", d[i]);
        printf("...\n");
    }
    return 0;
}

int factorial(int n, int d[])
{
    int len = 1;
    d[0] = 1;
    for (int k = 2; k <= n; k++) {
        int carry = 0;
        for (int i = 0; i < len; i++) {
            int product = d[i] * k + carry;
            d[i] = product % 10;
            carry = product / 10;
        }
        while (carry > 0) {
            d[len++] = carry % 10;
            carry /= 10;
        }
    }
    return len;
}
