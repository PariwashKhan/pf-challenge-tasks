#include <stdio.h>
#include <time.h>
#define MAXD 2600

int main(void)
{
    static int d[MAXD], e[MAXD / 4 + 2];
    clock_t t = clock();
    for (int run = 0; run < 100; run++) {
        int len = 1;
        d[0] = 1;
        for (int k = 2; k <= 1000; k++) {
            int carry = 0;
            for (int i = 0; i < len; i++) {
                int p = d[i] * k + carry;
                d[i] = p % 10;
                carry = p / 10;
            }
            while (carry > 0) { d[len++] = carry % 10; carry /= 10; }
        }
    }
    double slow = (double)(clock() - t) / CLOCKS_PER_SEC;
    t = clock();
    for (int run = 0; run < 100; run++) {
        int len = 1;
        e[0] = 1;
        for (int k = 2; k <= 1000; k++) {
            int carry = 0;
            for (int i = 0; i < len; i++) {
                int p = e[i] * k + carry;
                e[i] = p % 10000;
                carry = p / 10000;
            }
            while (carry > 0) { e[len++] = carry % 10000; carry /= 10000; }
        }
    }
    double fast = (double)(clock() - t) / CLOCKS_PER_SEC;
    printf("base 10    : %.3f s for 100 runs\n", slow);
    printf("base 10000 : %.3f s for 100 runs\n", fast);
    printf("speed-up   : %.1f times\n", slow / fast);
    return 0;
}
