#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LSB(i) ((i) & (-i))

typedef struct {
    size_t n; 
    int64_t *arr; 
} fenwick; 


fenwick *fw_create(size_t n)
{
    fenwick *res = malloc(sizeof(fenwick));

    if (res == NULL)
        return NULL;

    res->n = n;
    res->arr = malloc(sizeof(int64_t)*(n+1));

    if (res->arr == NULL) {
        free(res);
        return NULL;
    }

    memset(res->arr, 0, sizeof(int64_t)*(n+1));

    return res;
}

void fw_build(fenwick *fw, const int64_t *values)
{
    for (size_t i = 0; i < fw->n; i++) {
        fw->arr[i] = values[i];
    }
}

void fw_free(fenwick *fw) 
{
    if (fw == NULL)
        return;

    free(fw->arr);
    free(fw);
}

int64_t fw_sum(const fenwick *fw, size_t i) 
{
    if (fw == NULL)
        return 0;
    if (i == 0 || i > fw->n)
        return 0;

    int64_t sum = 0;
    
    while (i > 0) {
        sum += fw->arr[i];
        i -= LSB(i);
    }

    return sum;
}

int64_t fw_range_sum(const fenwick *fw, size_t i, size_t j)
{
    if (fw == NULL)
        return 0;
    if ((i == 0 || i > fw->n) || (j == 0 || j > fw->n))
        return 0;
    if (j < i)
        return 0;

    return fw_sum(fw, j) - fw_sum(fw, i-1);
}

void fw_add(fenwick *fw, size_t i, int64_t v)
{
    if (fw == NULL)
        return;
    if (i == 0 || i > fw->n)
        return;

    while (i <= fw->n) {
        fw->arr[i] += v; 
        i += LSB(i);
    }
}

static const int64_t data[200] = {
    47, -12, 33, 6, -54, 81, 25, -92, 10, 64,
    72, -5, 19, -77, 40, -8, 53, 90, -64, 31,
    -15, 27, -44, 58, 61, -21, 36, 12, -70, 9,
    28, 85, -56, 41, -33, 99, -100, 73, 26, -49,
    55, -38, 8, 7, -84, 91, 22, -6, 68, -29,
    14, 43, -95, 37, 11, -67, 18, 84, -46, 63,
    -53, 15, 59, -40, 95, -99, 20, 71, -74, 2,
    30, -17, 62, -86, 80, -52, 1, 76, -47, 35,
    9, -25, 98, -32, 88, -36, 50, -13, 3, -28,
    67, -7, 16, -65, 24, 60, -2, 56, -48, 13,
    97, -90, 32, 75, -45, 42, -63, 87, -26, 5,
    52, -4, 44, -85, 29, 79, -24, 93, -16, 66,
    -80, 46, -31, 17, -98, 82, -22, 70, -51, 4,
    38, -59, 28, -91, 23, 65, -41, 83, -3, 19,
    -18, 57, -93, 11, 77, -9, 54, -27, 49, -57,
    68, -1, 25, -30, 39, -60, 74, -12, 100, -35,
    8, -73, 90, -20, 45, -34, 61, -43, 37, -10,
    15, -68, 21, -96, 86, -55, 31, -39, 28, -50,
    19, -66, 24, -37, 84, -19, 59, -23, 42, -88,
    93, -6, 34, -64, 51, -11, 77, -5, 63, -14
};

int64_t naive_range_sum(const int64_t *arr, size_t n, size_t i, size_t j)
{
    if (!arr)
        return 0;
    if (i == 0 || j == 0 || i > n || j > n)
        return 0;
    if (j < i)
        return 0;

    int64_t sum = 0;
    while (i <= j) {
        sum += arr[i - 1];
        i++;
    }

    return sum;
}

int64_t naive_sum(const int64_t *arr, size_t n, size_t i)
{
    if (!arr)
        return 0;
    if (i == 0 || i > n)
        return 0;

    int64_t sum = 0;
    do {
        sum += arr[i - 1];
    } while (--i);

    return sum;
}

void run_tests(void)
{
    size_t n = 200;
    fenwick *fw = fw_create(n);
    for (size_t i = 1; i <= n; i++)
        fw_add(fw, i, data[i - 1]);

    printf("Running Fenwick tree correctness tests...\n");

    int errors = 0;
    for (size_t i = 1; i <= n; i++) {
        int64_t expected = naive_sum(data, n, i);
        int64_t got = fw_sum(fw, i);
        if (expected != got) {
            printf("Mismatch in prefix %zu: expected %ld, got %ld\n", i, expected, got);
            errors++;
        }
    }

    for (size_t i = 1; i <= n; i += 10) {
        for (size_t j = i; j <= n; j += 10) {
            int64_t expected = naive_range_sum(data, n, i, j);
            int64_t got = fw_range_sum(fw, i, j);
            if (expected != got) {
                printf("Mismatch in range [%zu,%zu]: expected %ld, got %ld\n", i, j, expected, got);
                errors++;
            }
        }
    }

    if (errors == 0)
        printf("All tests passed successfully!\n");
    else
        printf("%d mismatches detected.\n", errors);

    fw_free(fw);
}

int main(void)
{
    run_tests();
    return 0;
}
