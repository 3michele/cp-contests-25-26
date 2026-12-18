#include <stdio.h>

// a[0..n] holds n+1 values in [1,n]: returns the duplicate. Time O(n), space O(1).
int compute(const int *a)
{
    // Phase 1: find a meeting point inside the cycle.
    int p1 = a[0];
    int p2 = a[a[0]];
    while (p1 != p2) {
        p1 = a[p1];
        p2 = a[a[p2]];
    }

    // Phase 2: find the entry point of the cycle.
    p1 = 0;
    while (p1 != p2) {
        p1 = a[p1];
        p2 = a[p2];
    }

    return p1;
}

int main(void)
{
    int a[] = {2, 4, 6, 7, 6, 3, 1, 5, 8};
    int res = compute(a);
    printf("%d\n", res); // 6

    return 0;
}
