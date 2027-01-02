#include <stdio.h>

int main(void)
{
    long long s;
    int amount;

    printf("Seconds: ");
    scanf("%lld", &s);

    long long years = s / (365LL * 86400);
    long long rest = s % (365LL * 86400);
    long long days = rest / 86400;
    rest = rest % 86400;
    long long hours = rest / 3600;
    long long minutes = rest % 3600 / 60;
    long long seconds = rest % 60;

    printf("%lld s = %lld years, %lld days, %02lld:%02lld:%02lld\n",
           s, years, days, hours, minutes, seconds);

    printf("Amount (Rs): ");
    scanf("%d", &amount);

    printf("5000 x %d\n", amount / 5000);
    amount %= 5000;
    printf("1000 x %d\n", amount / 1000);
    amount %= 1000;
    printf(" 500 x %d\n", amount / 500);
    amount %= 500;
    printf(" 100 x %d\n", amount / 100);
    amount %= 100;
    printf("  50 x %d\n", amount / 50);
    amount %= 50;
    printf("  20 x %d\n", amount / 20);
    amount %= 20;
    printf("  10 x %d\n", amount / 10);
    amount %= 10;
    printf("Coins: Rs %d\n", amount);
    return 0;
}
