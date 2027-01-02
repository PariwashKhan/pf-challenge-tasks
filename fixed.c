#include <stdio.h>
/* Receipt printer, version 2 */
int main(void)
{
    printf("Item:\tPen\n");
    printf("Qty:\t%d\n", 3);
    printf("Price:\t%.1f\n", 25.5);
    printf("Total:\t%.1f\n", 3 * 25.5);
    printf("Note:\tPrices include 5%% tax\n");
    printf("Thank you for shopping!\n");
    printf("%s bought %d pens\n", "Ali", 3);
    return 0;
}
