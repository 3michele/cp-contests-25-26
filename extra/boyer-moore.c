#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Time = O(n), Space = O(1) (RAM model). 
int boyer_moore(const int* A, const size_t n)
{
    int candidate = 0; 
    int count = 0; 

    // Compute the candidate element
    for (size_t i = 0; i < n; i++) {
        if (count == 0)
            candidate = A[i];

        if (candidate == A[i])
            count++;
        else 
            count--;
    }

    // Check if the candidate is actually a majority element
    count = 0;
    for (size_t i = 0; i < n; i++) {
        if (A[i] == candidate)
            count++;
    }

    if (count > (int)n/2)
        return candidate; 
    // Flag value
    return -1;
}

int main(void)
{
    int A[] = {5, 3, 1, 1, 2, 1, 3, 1, 1};

    printf("res = %d\n", boyer_moore(A, 9));

    return 0;
}