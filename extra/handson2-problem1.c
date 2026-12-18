#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <stdint.h>

#define PARENT(i) (i >> 1)
#define LEFT(i) (i << 1)
#define RIGHT(i) (1 + (i << 1))


typedef struct {
    int data; 
    int lazy;
} st_node; 

typedef struct {
    size_t size; 
    size_t n; 
    st_node *items;
} seg_tree;

static inline int min(int a, int b) { return (a < b ? a : b); }
static inline int max(int a, int b) { return (a > b ? a : b); }


seg_tree *st_build(const int *__a, size_t __n)
{
    seg_tree *st = malloc(sizeof(seg_tree));
    st->n = __n;

    size_t size = 1; 
    while (size < __n)
        size <<= 1; 
    st->size = size; 

    st->items = malloc(sizeof(st_node)*2*size);
    
    for (size_t i = size + st->n; i < 2*st->size; i++) {
        st->items[i].data = INT_MIN;
        st->items[i].lazy = INT_MAX;
    }

    for (size_t i = size; i < size + __n; i++) {
        st->items[i].data = __a[i-size];
        st->items[i].lazy = INT_MAX;
    }

    for (size_t i = size-1; i >= 1; i--) {
        st->items[i].data = max(st->items[LEFT(i)].data, st->items[RIGHT(i)].data);
        st->items[i].lazy = INT_MAX;
    }

    return st;
}

void st_free(seg_tree *st)
{
    free(st->items);
    free(st);
}

static int compute_range_max(const seg_tree *st, size_t i, size_t j, size_t index, size_t l, size_t r) 
{
    if (r < i || l > j)
        return INT_MIN;
    
    if (l == r) {
        st->items[index].data = min(st->items[index].data, st->items[index].lazy);
        st->items[index].lazy = INT_MAX;
        return st->items[index].data;;
    }

    // Update lazy
    if (st->items[index].lazy != INT_MAX) {
        // Propagate if not a leave
        st->items[LEFT(index)].lazy = st->items[index].lazy;
        st->items[RIGHT(index)].lazy = st->items[index].lazy;
        st->items[index].lazy = INT_MAX;
    }

    if (l >= i && r <= j)
        return st->items[index].data;
    
    size_t p = l + ((r-l)>>1);
    int max_l = compute_range_max(st, i, j, LEFT(index), l, p);
    int max_r = compute_range_max(st, i, j, RIGHT(index), p+1, r);
    return max(max_l, max_r);
}

int st_range_max(const seg_tree *st, size_t i, size_t j)
{
    return compute_range_max(st, i, j, 1, 1, st->size);
}

static void compute_update(seg_tree *st, size_t i, size_t j, size_t index, size_t l, size_t r, int k)
{
    if (r < i || l > j)
        return;

        // Update lazy
    if (st->items[index].lazy != INT_MAX) {
        // Propagate if not a leave
        st->items[LEFT(index)].lazy = st->items[index].lazy;
        st->items[RIGHT(index)].lazy = st->items[index].lazy;
        st->items[index].lazy = INT_MAX;
    }

    // Leaf node
    if (l == r) {
        st->items[index].data = min(st->items[index].data, st->items[index].lazy);
        st->items[index].data = min(st->items[index].data, k);
        st->items[index].lazy = INT_MAX;
        return;
    }

    if (l >= i && r <= j) {
        if (st->items[index].data > k) {
            st->items[index].data = k;
            st->items[LEFT(index)].lazy = k; 
            st->items[RIGHT(index)].lazy = k; 
        }
        return;
    }

    size_t p = l + ((r-l)>>1);
    compute_update(st, i, j, LEFT(index), l, p, k);
    compute_update(st, i, j, RIGHT(index), p+1, r, k);
    st->items[index].data = max(
        min(st->items[LEFT(index)].data, st->items[LEFT(index)].lazy), 
        min(st->items[RIGHT(index)].data, st->items[RIGHT(index)].lazy)
    );
}

void st_update(seg_tree *st, size_t i, size_t j, int k)
{
    compute_update(st, i, j, 1, 1, st->size, k);
}

int main(void)
{
    size_t n, m;

    FILE *file = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");

    fscanf(file, "%zu %zu", &n, &m);

    int *a = calloc(n, sizeof(int));
    for (size_t i = 0; i < n; i++) 
        fscanf(file, "%d", &a[i]);

    seg_tree *st = st_build(a, n);
    
    for (size_t i = 0; i < m; i++) {
        int8_t c; 
        fscanf(file, "%hhd", &c);

        if (c) {
            size_t x, y;
            fscanf(file, "%zu %zu", &x, &y);
            int res = st_range_max(st, x, y);
            fprintf(out, "%d\n", res);
        } else {
            size_t x, y; 
            int k;
            fscanf(file, "%zu %zu %d", &x, &y, &k);
            st_update(st, x, y, k);
        }
    }

    fclose(file);
    fclose(out);
    st_free(st);
    free(a);

    return 0;
}