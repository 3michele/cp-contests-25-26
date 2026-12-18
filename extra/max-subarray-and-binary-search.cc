#include <stdlib.h> 
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>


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



// binary search (recursive)
int32_t binary_search(const int32_t *arr, const int32_t i, const int32_t j, int32_t x) 
{
    if (i > j)  
        return -1;

    int32_t p = i + ((j - i) >> 1); 
    if (arr[p] == x) 
        return p; 
    else if (x < arr[p])
        return binary_search(arr, i, p-1, x);
    else 
        return binary_search(arr, p+1, j, x);
}

// binary search (iterative)
int32_t binary_search_iterative(const int32_t *arr, const int n, const int32_t x)
{
    int32_t i = 0, j = n-1; 

    while (i <= j) {
        int32_t p = i + ((j - i) >> 1);
        if (arr[p] == x)
            return p; 
        if (x < arr[p])
            j = p-1; 
        else 
            i = p+1;
    }

    return -1;
}

// binary search (continues to search the smallest solution, once one solution has been found)
int32_t binary_search_smallest(const int32_t *arr, const size_t n, const int32_t x)
{
    // Signed, since j becomes -1 when x is smaller than every element.
    ptrdiff_t i = 0, j = (ptrdiff_t)n-1;
    int32_t res = -1;
    while (i <= j) {
        ptrdiff_t p = i + ((j - i) >> 1);
        if (x == arr[p]) {
            // Starts to find the smallest k in {0, .., n-1} : arr[k] == x
            res = p;
            j = p-1;
        } else if (x < arr[p]) 
            j = p-1;
        else 
            i = p+1;
    }
    return res;
}




int main(void) 
{
    int32_t arr[] = {0, 1, 2, 3, 4, 5, 5, 5, 8, 9};
    printf("%d\n", binary_search(arr, 0, 9, 4));
    printf("%d\n", binary_search_iterative(arr, 10, 4));
    printf("%d\n", binary_search_smallest(arr, 10, 4));

    return 0;   
}