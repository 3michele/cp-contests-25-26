#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

/*
    Square root decomposition

    Sqrt decomposition is a technique which allows us to perform range queries on in O(sqrt(n)). 

    - Sqrt-decomposition based data structure 
        Problem: given A[0,..,n-1] implement a data structure to find the sum of the elements A[l,r] in O(sqrt(n)), for every l, r. 

        The key idea is preprocessing: we divide the array A in blocks of size sqrt(n), practically ceil(sqrt(n)), thus creating sqrt(n) 
        blocks, practically ceil(sqrt(n)). 

        The last block may have fewer items than all the previous ones, but this does not impact the performance (clearly) and the 
        implementation. 

        Now, we can compute the following in O(sqrt(n)): 
            - RangeSum(A,l,r) + RangeUpdate(A,l,r);
            - RangeMin(A,l,r) + RangeUpdate(A,l,r);
            - RangeMax(A,l,r) + RangeUpdate(A,l,r).
*/

/*
    Computes sum{A[i] : l <= i <= r}. 

    S[0,...,s-1] : S[i] = sum{A[i*s,...,(i+1)*s-1]}. 

    Time complexity: O(sqrt(n)).
*/
int range_sum(const int *A, size_t n, const int *S, size_t s, size_t l, size_t r)
{
    size_t bucket_l = l/s; 
    size_t bucket_r = r/s; 
    int sum = 0;

    if (bucket_l == bucket_r) {
        for (size_t i = l; i <= r; i++)
            sum += A[i];
    } else {
        // Left tail
        size_t end_l = (bucket_l+1)*s - 1;
        for (size_t i = l; i <= end_l; i++)
            sum += A[i];
        // Right tail
        size_t start_r = bucket_r*s;
        for (size_t i = start_r; i <= r; i++)
            sum += A[i];
        // Middle
        for (size_t i = bucket_l+1; i <= bucket_r-1; i++)
            sum += S[i];
    }

    return sum;
}

/*
    Computes min{A[i]  : l <= i <= r}. 

    S[0,...,s-1] : S[i] = min{A[i*s,...,(i+1)*s-1]}. 

    Time complexity: O(sqrt(n)).
*/
int range_min(const int *A, size_t n, const int *S, size_t s, size_t l, size_t r)
{
    size_t bucket_l = l/s; 
    size_t bucket_r = r/s; 
    int min = INT32_MAX;

    if (bucket_l == bucket_r) {
        for (size_t i = l; i <= r; i++) 
            if (A[i] < min)
                min = A[i];
    } else {
         // Left tail
        size_t end_l = (bucket_l+1)*s - 1;
        for (size_t i = l; i <= end_l; i++)
            if (A[i] < min)
                min = A[i];
        // Right tail
        size_t start_r = bucket_r*s;
        for (size_t i = start_r; i <= r; i++)
            if (A[i] < min)
                min = A[i];
        // Middle
        for (size_t i = bucket_l+1; i <= bucket_r-1; i++)
            if (S[i] < min)
                min = S[i];
    }

    return min;
}

/*
    Computes max{A[i]  : l <= i <= r}. 

    S[0,...,s-1] : S[i] = max{A[i*s,...,(i+1)*s-1]}. 

    Time complexity: O(sqrt(n)).
*/
int range_max(const int *A, size_t n, const int *S, size_t s, size_t l, size_t r)
{
    size_t bucket_l = l/s; 
    size_t bucket_r = r/s; 
    int max = INT32_MIN;

    if (bucket_l == bucket_r) {
        for (size_t i = l; i <= r; i++) 
            if (A[i] > max)
                max = A[i];
    } else {
         // Left tail
        size_t end_l = (bucket_l+1)*s - 1;
        for (size_t i = l; i <= end_l; i++)
            if (A[i] > max)
                max = A[i];
        // Right tail
        size_t start_r = bucket_r*s;
        for (size_t i = start_r; i <= r; i++)
            if (A[i] > max)
                max = A[i];
        // Middle
        for (size_t i = bucket_l+1; i <= bucket_r-1; i++)
            if (S[i] > max)
                max = S[i];
    }

    return max;
}


void update_min(int *A, size_t n, size_t s, size_t l, size_t r, int *block_min, int *block_inc, int x)
{
    size_t block_l = l/s; 
    size_t block_r = r/s; 

    if (block_l == block_r) {
        for (size_t i = l; i <= r; i++) {
            A[i] += x; 
            if (A[i] < block_min[block_l])
                block_min[block_l] = A[i];
        }
    } else {
        size_t end_l = (block_l+1)*s-1;
        // Left block is taken completely
        if (l % s == 0) {
            block_inc[block_l] += x; 
            block_min[block_l] += x; 
        } else {
            for (size_t i = l; i <= end_l; i++) { 
                A[i] += x; 
                if (A[i] < block_min[block_l]) 
                    block_min[block_l] = A[i]; 
            }
        }

        // Right block is taken completely. 
        if (r == (block_r+1)*s-1) {
            block_inc[block_r] += x; 
            block_min[block_r] += x; 
        } else {
            size_t start_r = block_r*s; 
            for (size_t i = start_r; i <= r; i++) { 
                A[i] += x; 
                if (A[i] < block_min[block_r]) 
                block_min[block_r] = A[i]; 
            }
        }

        for (size_t i = block_l+1; i <= block_r-1; i++) {
            block_inc[i] += x; // Lazy update
            block_min[i] += x; 
        }
    }
}

int main(void)
{

    return 0;
}

/*
    single_update(a,i) = a[i] + b[i/s]    O(1)
    range_update(a,b,i,j,x)
        b[k] += x for all blocks i/s < k < j/s
        O(sqrt(n)) updates for left tail and right tail

        -> O(sqrt(n))
    max / min / sum / zeroes / etc. range queries O(sqrt(n))

    range queries + range updates: 2 auxiliary arrays 
      a[0,...,n-1]       
      b[0,...,sqrt(n)-1]   b[k] = sum in block k
      c[0,...,sqrt(n)-1]   c[k] = pending value which must be considered when returning the answer for a query [l,r] (pending update, lazy
        update).
    
    Mo's algorithm
*/