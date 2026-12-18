#include "segment-tree.h"
#include <limits.h>

// Iterative version
static void seg_build_(seg_tree *st, const ll* items) 
{
    // Init INF leaves
    for (size_t i = st->size + st->n; i < 2*st->size; i++) {
        st->items[i].data = LLONG_MAX;
        st->items[i].lazy = 0;
    }

    // Init real leaves
    for (size_t i = 0; i < st->n; i++) {
        st->items[i + st->size].data = items[i];
        st->items[i + st->size].lazy = 0;
    }

    // Init internal nodes
    for (size_t i = st->size-1; i >= 1; i--) {
        st->items[i].data = MIN(st->items[LEFT(i)].data, st->items[RIGHT(i)].data);
        st->items[i].lazy = 0;
    }
}

seg_tree *seg_build(const ll *items, size_t n)
{
    seg_tree *st = malloc(sizeof(seg_tree));
    st->n = n; 
    size_t size = 1; 
    while (size < n)
        size <<= 1; 
    st->size = size; 
    st->items = malloc(sizeof(st_node)*2*size);

    seg_build_(st, items);

    return st; 
}

void seg_free(seg_tree *st)
{
    free(st->items);
    free(st);
}

// We start from the root and then we recurse on its children; instead, with the single update(i,v) we started from the leaf 
// and went upwords. 
static void seg_range_update_rec(seg_tree *st, size_t i, size_t j, size_t index, size_t l, size_t r, ll value)
{
    if (l > j || r < i)
        return; 

    // Update lazy 
    ll current_lazy = st->items[index].lazy;
    if (current_lazy != 0) {
        st->items[index].data += current_lazy;
        
        if (l != r) {
            st->items[LEFT(index)].lazy += current_lazy;
            st->items[RIGHT(index)].lazy += current_lazy;
        }

        st->items[index].lazy = 0;
    }

    // Update data
    if (l >= i && r <= j) {
        st->items[index].data += value; 
        
        if (l != r) {
            st->items[LEFT(index)].lazy += value; 
            st->items[RIGHT(index)].lazy += value; 
        }
    } else {
        size_t p = l + ((r - l)>>1);
        seg_range_update_rec(st, i, j, LEFT(index), l, p, value);
        seg_range_update_rec(st, i, j, RIGHT(index), p+1, r, value);

        st->items[index].data = MIN(st->items[LEFT(index)].data, st->items[RIGHT(index)].data);
    }
}

void seg_range_update(seg_tree *st, size_t i, size_t j, ll value)
{
    seg_range_update_rec(st, i, j, 1, 1, st->size, value);
}

ll seg_range_query_rec(seg_tree *st, size_t i, size_t j, size_t index, size_t l, size_t r) 
{
    if (l > j || r < i)
        return LLONG_MAX;

    // Update lazy
    if (st->items[index].lazy != 0) {
        st->items[index].data += st->items[index].lazy; 

        if (l != r) {
            st->items[LEFT(index)].lazy += st->items[index].lazy;
            st->items[RIGHT(index)].lazy += st->items[index].lazy;
        }

        st->items[index].lazy = 0;
    }

    // Query
    if (l >= i && r <= j) 
        return st->items[index].data;
    size_t p = l + ((r-l)>>1);
    ll min_l = seg_range_query_rec(st, i, j, LEFT(index), l, p);
    ll min_r = seg_range_query_rec(st, i, j, RIGHT(index), p+1, r);
    return MIN(min_l, min_r);
}

ll seg_range_query(seg_tree *st, size_t i, size_t j)
{
    return seg_range_query_rec(st, i, j, 1, 1, st->size);
}

