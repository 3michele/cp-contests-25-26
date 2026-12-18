// #include <stdlib.h>
// #include <math.h>

// int int_cmp(const int* a_ptr, const int* b_ptr) 
// {
//     int a = *(const int *)a_ptr;
//     int b = *(const int *)b_ptr; 

//     if (a > b)
//         return 1; 
//     if (a == b)
//         return 0; 
//     return -1;
// }

// long int compute_k(const void *A, const size_t n, const void *e, int (*cmp)(const void*, const void*))
// {
//     size_t index = 1;
//     for (size_t k = 0; k <= (size_t)floor(log2(n)); k++) {
//         if (cmp(A+index, e) >= 0)
//             return (long int)index;
//     }
//     return -1;
// }


// int binary_search(const void *A, const size_t i, const size_t j, const void* e, int (*cmp)(const void*, const void*)) 
// {
//     if (i > j)
//         return -1;
//     size_t p = i + ((j-i)>>1);

//     int res = cmp(A[p], e); 
//     if (res == 0)
//         return p;
//     else if (res < 0)
//         return binary_search(A, p+1, j, e, cmp);
//     else 
//         return binary_search(A, i, p, e, cmp);
// }

// /*
//     Exponential search over (sorted) array A[1,n]. 

//     1. find min{k in N | A[2^k] >= e}; 
//     2. compute binary search in A[2^(k-1), 2^k].
// */
// int exp_search(const void *A, const size_t n, const void* e, int (*cmp)(const void*, const void*)) 
// {
//     int index = compute_k(A, n, e, cmp);
//     if (index == -1)
//         return -1;
//     return binary_search(A,index >> 1, index, e, cmp);
// }

// int main(void) {
//     int A[] = {1,2,3,4,5,6};
//     int res = exp_search(A)

//     return 0;
// }