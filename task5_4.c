#include <stdio.h>

int main(void)
{
    int rows;
    printf("Rows (1-13): ");
    if (scanf("%d", &rows) != 1 || rows < 1 || rows > 13) {
        printf("Invalid number of rows.\n");
        return 1;
    }

    /* Part A */
    for (int r = 0; r < rows; r++) {
        for (int s = 0; s < rows - 1 - r; s++)
            printf("  ");
        long long value = 1;
        for (int k = 0; k <= r; k++) {
            printf("%4lld", value);
            value = value * (r - k) / (k + 1);
        }
        printf("\n");
    }

    /* Part B */
    printf("\n");
    for (int r = 0; r < 32; r++) {
        for (int s = 0; s < 31 - r; s++)
            printf(" ");
        long long value = 1;
        for (int k = 0; k <= r; k++) {
            printf("%c ", value % 2 == 1 ? '*' : ' ');
            value = value * (r - k) / (k + 1);
        }
        printf("\n");
    }
    return 0;
}
