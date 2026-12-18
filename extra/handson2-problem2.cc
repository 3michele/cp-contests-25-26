#include <bits/stdc++.h>

#define PARENT(i) (i >> 1)
#define LEFT(i) (i << 1)
#define RIGHT(i) (1 + (i << 1))


typedef struct {
    size_t n; 
    size_t size; 
    std::vector<std::unordered_set<int>> items;
} stree; 

static void st_build(stree *st, const int *a) 
{
    // Init fake leaves 
    for (size_t i = st->size + st->n; i < 2*st->size; i++)
        st->items[i] = {};
    
    // Init leaves
    for (size_t i = st->size; i < st->size + st->n; i++) 
        st->items[i].insert(a[i - st->size]);
    
    // Build internal nodes
    for (int i = st->size - 1; i >= 1; i--) {
        // Merge left child
        for (const auto& value : st->items[LEFT(i)]) {
            st->items[i].insert(value);
        }
        // Merge right child
        for (const auto& value : st->items[RIGHT(i)]) {
            st->items[i].insert(value);
        }
    }
}

stree *st_create(const int *items, size_t n)
{
    stree *st = new stree();
    st->n = n;
    size_t size = 1; 
    while (size < n)
        size <<= 1; 
    st->size = size; 
    st->items.resize(2*size);
    st_build(st, items);

    return st;
}

bool st_range_query_rec(const stree *st, size_t index, size_t i, size_t j, size_t l, size_t r, int k) 
{
    if (r < i || l > j)
        return false; 
    if (l >= i && r <= j)
        return st->items[index].count(k) > 0;
    size_t p = l + ((r-l) >> 1);
    return st_range_query_rec(st, LEFT(index), i, j, l, p, k) || 
        st_range_query_rec(st, RIGHT(index), i, j, p+1, r, k);
}

bool st_range_query(const stree *st, size_t i, size_t j, int k)
{
    return st_range_query_rec(st, 1, i+1, j+1, 1, st->size, k);
}


typedef struct {
    size_t l;
    size_t r; 
    int k;
} query;

int cmp_int(const void *__a, const void *__b)
{
    const int *a = (int *)__a;
    const int *b = (int *)__b;
    return *a - *b;
}

void init(int *a, const int *start, const int *end, int n)
{
    int pos = 0, c = 0;
    int i = 0, j = 0;

    while (i < n && j < n) {
        if (start[i] <= end[j]) {
            while (pos < start[i])
                a[pos++] = c;
            c++;
            i++;
        } else {
            while (pos <= end[j])
                a[pos++] = c; 
            c--;
            j++;
        }
    }

    // here: pos = start[n-1]
    for (; j < n; j++) {
            while (pos <= end[j])
                a[pos++] = c; 
        c--;
    }
}

void compute(int *start, int *end, const query * q, int n, int m)
{
    qsort(start, n, sizeof(int), cmp_int);
    qsort(end, n, sizeof(int), cmp_int);

    int *a = (int *)calloc(n, sizeof(int));

    init(a, start, end, n);

    printf("Printing array\n");
    for (size_t i = 0; i < n; i++)
        printf("%d ", a[i]);
    putchar('\n');

    stree *st = st_create(a, n);

    for (int i = 0; i < m; i++) {
        bool res = st_range_query(st, q[i].l, q[i].r, q[i].k);
        printf("%hhd\n", res);
    }

    delete st;
    free(a);
}

int main(void)
{
    int n, m; 
    scanf("%d %d", &n, &m);

    int *start = (int *)malloc(sizeof(int)*n);
    int *end = (int *)malloc(sizeof(int)*n);
    query *q = (query *)malloc(sizeof(query)*m);

    for (int i = 0; i < n; i++)
        scanf("%d %d", &start[i], &end[i]);

    for (int i = 0; i < m; i++)
        scanf("%zu %zu %d", &q[i].l, &q[i].r, &q[i].k);

    compute(start, end, q, n, m);

    free(start);
    free(end);
    free(q);

    return 0;
}
