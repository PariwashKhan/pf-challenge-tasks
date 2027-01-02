#include <stdio.h>

int main(void)
{
    int month, year;
    printf("Month and year: ");
    if (scanf("%d %d", &month, &year) != 2 || month < 1 || month > 12 || year < 1583) {
        printf("Invalid month or year.\n");
        return 1;
    }

    int m = month, y = year;
    if (m < 3) {
        m = m + 12;
        y = y - 1;
    }
    int K = y % 100;
    int J = y / 100;
    int h = (1 + 13 * (m + 1) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    int start = (h + 6) % 7;          /* 0 = Sunday */

    int leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    int days;
    switch (month) {
        case 2:  days = leap ? 29 : 28; break;
        case 4:
        case 6:
        case 9:
        case 11: days = 30; break;
        default: days = 31;
    }

    switch (month) {
        case 1:  printf("    January %d\n", year); break;
        case 2:  printf("   February %d\n", year); break;
        case 3:  printf("     March %d\n", year); break;
        case 4:  printf("     April %d\n", year); break;
        case 5:  printf("      May %d\n", year); break;
        case 6:  printf("     June %d\n", year); break;
        case 7:  printf("     July %d\n", year); break;
        case 8:  printf("    August %d\n", year); break;
        case 9:  printf("   September %d\n", year); break;
        case 10: printf("    October %d\n", year); break;
        case 11: printf("   November %d\n", year); break;
        case 12: printf("   December %d\n", year); break;
    }
    printf("Su Mo Tu We Th Fr Sa\n");

    for (int i = 0; i < start; i++)
        printf("   ");

    for (int day = 1; day <= days; day++) {
        printf("%2d", day);
        if ((day + start) % 7 == 0 || day == days)
            printf("\n");
        else
            printf(" ");
    }
    return 0;
}
