#include <stdio.h>

#define SIZE(a) ((int)(sizeof(a) / sizeof((a)[0])))

void reverse(int a[], int lo, int hi);
void rotateRight(int a[], int n, int k);
int removeDuplicates(int a[], int n);   /* sorted input */
int merge(const int a[], int n, const int b[], int m, int out[]);
int firstIndex(const int a[], int n, int key);
int lastIndex(const int a[], int n, int key);
void printArray(const int a[], int n);

int main(void)
{
    int r[] = {1, 2, 3, 4, 5, 6, 7};
    rotateRight(r, SIZE(r), 10);
    printf("rotateRight by 10 : ");
    printArray(r, SIZE(r));

    int d[] = {1, 1, 2, 3, 3, 3, 4, 7, 7, 9};
    int len = removeDuplicates(d, SIZE(d));
    printf("without duplicates : ");
    printArray(d, len);

    int a[] = {1, 5, 5, 9, 21};
    int b[] = {2, 5, 8, 13};
    int out[SIZE(a) + SIZE(b)];
    int total = merge(a, SIZE(a), b, SIZE(b), out);
    printf("merged : ");
    printArray(out, total);

    int s[] = {1, 4, 4, 4, 4, 7, 9, 9};
    int keys[] = {4, 9, 5};
    for (int i = 0; i < SIZE(keys); i++) {
        int f = firstIndex(s, SIZE(s), keys[i]);
        if (f < 0) {
            printf("%d: not found\n", keys[i]);
        } else {
            int l = lastIndex(s, SIZE(s), keys[i]);
            printf("%d: first %d, last %d, count %d\n", keys[i], f, l, l - f + 1);
        }
    }
    return 0;
}

void reverse(int a[], int lo, int hi)
{
    while (lo < hi) {
        int t = a[lo];
        a[lo++] = a[hi];
        a[hi--] = t;
    }
}

void rotateRight(int a[], int n, int k)
{
    if (n <= 0) return;
    k %= n;
    reverse(a, 0, n - 1);
    reverse(a, 0, k - 1);
    reverse(a, k, n - 1);
}

int removeDuplicates(int a[], int n)
{
    if (n == 0) return 0;
    int w = 1;
    for (int i = 1; i < n; i++)
        if (a[i] != a[w - 1])
            a[w++] = a[i];
    return w;
}

int merge(const int a[], int n, const int b[], int m, int out[])
{
    int i = 0, j = 0, k = 0;
    while (i < n && j < m)
        out[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n)
        out[k++] = a[i++];
    while (j < m)
        out[k++] = b[j++];
    return k;
}

int firstIndex(const int a[], int n, int key)
{
    int lo = 0, hi = n - 1, found = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) {
            found = mid;
            hi = mid - 1;
        } else if (a[mid] < key) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return found;
}

int lastIndex(const int a[], int n, int key)
{
    int lo = 0, hi = n - 1, found = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) {
            found = mid;
            lo = mid + 1;
        } else if (a[mid] < key) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return found;
}

void printArray(const int a[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%s%d", i ? " " : "", a[i]);
    printf("\n");
}
