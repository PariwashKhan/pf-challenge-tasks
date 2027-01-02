#include <stdio.h>

int main(void)
{
    int num;
    printf("Number (1-3999): ");
    if (scanf("%d", &num) != 1 || num < 1 || num > 3999) {
        printf("Invalid number.\n");
        return 1;
    }

    printf("%d = ", num);
    int n = num;
    while (n >= 1000) { printf("M");  n -= 1000; }
    if (n >= 900)     { printf("CM"); n -= 900; }
    if (n >= 500)     { printf("D");  n -= 500; }
    if (n >= 400)     { printf("CD"); n -= 400; }
    while (n >= 100)  { printf("C");  n -= 100; }
    if (n >= 90)      { printf("XC"); n -= 90; }
    if (n >= 50)      { printf("L");  n -= 50; }
    if (n >= 40)      { printf("XL"); n -= 40; }
    while (n >= 10)   { printf("X");  n -= 10; }
    if (n >= 9)       { printf("IX"); n -= 9; }
    if (n >= 5)       { printf("V");  n -= 5; }
    if (n >= 4)       { printf("IV"); n -= 4; }
    while (n >= 1)    { printf("I");  n -= 1; }
    printf("\n");

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;                              /* skip the leftover newline */

    printf("Roman numeral: ");
    int total = 0, previous = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        int value = 0;
        switch (c) {
            case 'I': case 'i': value = 1;    break;
            case 'V': case 'v': value = 5;    break;
            case 'X': case 'x': value = 10;   break;
            case 'L': case 'l': value = 50;   break;
            case 'C': case 'c': value = 100;  break;
            case 'D': case 'd': value = 500;  break;
            case 'M': case 'm': value = 1000; break;
            default:
                printf("Error: '%c' is not a Roman digit.\n", c);
                return 1;
        }
        total += value;
        if (previous < value)
            total -= 2 * previous;
        previous = value;
    }
    printf("Value = %d\n", total);
    return 0;
}
