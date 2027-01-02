#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter a 5-digit number: ");
    scanf("%d", &n);

    int a = n / 10000;
    int b = n / 1000 % 10;
    int c = n / 100 % 10;
    int d = n / 10 % 10;
    int e = n % 10;

    int reversed = e * 10000 + d * 1000 + c * 100 + b * 10 + a;
    int swapped = e * 10000 + b * 1000 + c * 100 + d * 10 + a;
    int left = n % 10000 * 10 + a;
    int right = e * 10000 + n / 10;

    printf("Digits      : %d %d %d %d %d\n", a, b, c, d, e);
    printf("Reversed    : %05d\n", reversed);
    printf("Digit sum   : %d\n", a + b + c + d + e);
    printf("Swap ends   : %05d\n", swapped);
    printf("Rotate left : %05d\n", left);
    printf("Rotate right: %05d\n", right);
    printf("Difference n - reverse = %d\n", n - reversed);
    return 0;
}
