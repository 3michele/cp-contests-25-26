#ifndef SEGMENT_TREE_H

#define SEGMENT_TREE_H

#include <stdlib.h>

#define PARENT(i) (i >> 1)
#define LEFT(i) (i << 1)
#define RIGHT(i) (1 + (i << 1))
#define MIN(a,b) ((a) <= (b) ? (a) : (b))

typedef long long ll; 

typedef struct {
    ll data; 
    ll lazy; 
} st_node; 

typedef struct {
    size_t n;
    size_t size; 
    st_node *items;
} seg_tree; 

seg_tree *seg_build(const ll *items, size_t n);
void seg_free(seg_tree *st);
void seg_range_update(seg_tree *st, size_t i, size_t j, ll value);
ll seg_range_query(seg_tree *st, size_t i, size_t j);

#endif