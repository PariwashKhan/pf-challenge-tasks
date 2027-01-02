#include <stdio.h>

int isLeap(int y);
int daysInMonth(int m, int y);
int isValidDate(int d, int m, int y);
int dayOfYear(int d, int m, int y);
long dayNumber(int d, int m, int y);
int dayOfWeek(int d, int m, int y);
void ageYMD(int bd, int bm, int by, int td, int tm, int ty,
            int *years, int *months, int *days);
void printDay(int w);

int main(void)
{
    int bd, bm, by, td, tm, ty;
    printf("Birth date (d m y): ");
    scanf("%d %d %d", &bd, &bm, &by);
    printf("Today (d m y): ");
    scanf("%d %d %d", &td, &tm, &ty);

    if (!isValidDate(bd, bm, by) || !isValidDate(td, tm, ty)) {
        printf("Invalid date.\n");
        return 1;
    }
    long born = dayNumber(bd, bm, by);
    long now = dayNumber(td, tm, ty);
    if (born > now) {
        printf("Birth date is after today.\n");
        return 1;
    }

    printf("Born on a ");
    printDay(dayOfWeek(bd, bm, by));
    printf(", day %d of %d\n", dayOfYear(bd, bm, by), by);
    printf("Days lived: %ld\n", now - born);

    int years, months, days;
    ageYMD(bd, bm, by, td, tm, ty, &years, &months, &days);
    printf("Age: %d years, %d months, %d days\n", years, months, days);

    int ny = ty;
    int nd = bd;
    if (bm == 2 && bd == 29 && !isLeap(ny))
        nd = 28;
    if (dayNumber(nd, bm, ny) < now) {
        ny++;
        nd = bd;
        if (bm == 2 && bd == 29 && !isLeap(ny))
            nd = 28;
    }
    printf("Next birthday: %02d/%02d/%d (", nd, bm, ny);
    printDay(dayOfWeek(nd, bm, ny));
    printf("), in %ld days\n", dayNumber(nd, bm, ny) - now);
    return 0;
}

int isLeap(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int daysInMonth(int m, int y)
{
    switch (m) {
        case 2: return isLeap(y) ? 29 : 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

int isValidDate(int d, int m, int y)
{
    return y >= 1 && m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(m, y);
}

int dayOfYear(int d, int m, int y)
{
    int total = d;
    for (int i = 1; i < m; i++)
        total += daysInMonth(i, y);
    return total;
}

long dayNumber(int d, int m, int y)
{
    long p = y - 1;
    return p * 365 + p / 4 - p / 100 + p / 400 + dayOfYear(d, m, y);
}

/* 0 = Sunday. Day 1 (1/1/0001) was a Monday. */
int dayOfWeek(int d, int m, int y)
{
    return (int)(dayNumber(d, m, y) % 7);
}

void ageYMD(int bd, int bm, int by, int td, int tm, int ty,
            int *years, int *months, int *days)
{
    *years = ty - by;
    *months = tm - bm;
    *days = td - bd;
    if (*days < 0) {
        int pm = (tm == 1) ? 12 : tm - 1;
        int py = (tm == 1) ? ty - 1 : ty;
        int len = daysInMonth(pm, py);
        int anchor = bd > len ? len : bd;
        *days = len - anchor + td;
        (*months)--;
    }
    if (*months < 0) {
        *months += 12;
        (*years)--;
    }
}

void printDay(int w)
{
    switch (w) {
        case 0: printf("Sunday"); break;
        case 1: printf("Monday"); break;
        case 2: printf("Tuesday"); break;
        case 3: printf("Wednesday"); break;
        case 4: printf("Thursday"); break;
        case 5: printf("Friday"); break;
        case 6: printf("Saturday"); break;
    }
}
