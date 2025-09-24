#include <stdlib.h> 
#include <stdio.h>


inline int maxx(const int a, const int b) 
{
    return (a > b ? a : b);
}

// O(n*log n)
int compute1(int *arr, const int i, const int j)
{
    if (i == j)
        return arr[i];

    int p = (i + j) >> 1;
    int left = compute1(arr, i, p);
    int right = compute1(arr, p+1, j);

    int now = arr[p];
    int max = arr[p];
    for (int k = p-1; k >= i; k--) {
        now += arr[k];
        if (now > max) 
            max = now;
    }

    int max_r = arr[p+1];
    now = arr[p+1];
    for (int k = p+2; k <= j; k++) {
        now += arr[k];
        if (now > max_r)
            max_r = now;
    }

    max += max_r; 
    
    return maxx(max, maxx(left, right));
}

// O(n)
int compute2(int *arr, int n)
{
    int now = arr[0]; 
    int max = arr[0];

    for (int i = 1; i < n; i++) {
        now = maxx(arr[i], now + arr[i]);

        if (now > max)
            max = now;
    }

    return max;
}

inline int max_sub_array(int *arr, int n)
{
    return compute2(arr, n);
}

int main(void) 
{
    int arr[] = {-2, 1};
    printf("%d\n", max_sub_array(arr, 2));

    return 0;   
}