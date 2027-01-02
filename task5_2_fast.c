#include <stdio.h>

int main(void)
{
    long long limit;
    printf("Upper limit N: ");
    scanf("%lld", &limit);

    long long longStart = 1, longSteps = 0;
    long long peakStart = 1, bestPeak = 1;

    for (long long s = 1; s < limit; s++) {
        long long n = s, peak = s, steps = 0;
        while (n != 1) {
            if (n % 2 == 0) {
                n = n / 2;
                steps++;
            } else {
                long long up = 3 * n + 1;
                if (up > peak)
                    peak = up;
                n = up / 2;
                steps += 2;
            }
        }
        if (steps > longSteps) {
            longSteps = steps;
            longStart = s;
        }
        if (peak > bestPeak) {
            bestPeak = peak;
            peakStart = s;
        }
    }

    printf("Longest chain below %lld: start %lld, %lld steps\n", limit, longStart, longSteps);
    printf("Highest peak below %lld: start %lld reaches %lld\n", limit, peakStart, bestPeak);
    printf("First 12 terms from %lld:", longStart);
    long long n = longStart;
    for (int i = 0; i < 12; i++) {
        printf(" %lld", n);
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
    }
    printf(" ...\n");
    return 0;
}
