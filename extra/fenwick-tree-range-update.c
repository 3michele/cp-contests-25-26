#include <stdlib.h>
#include <stdint.h>

#define LSB(i) ((i) & (-i))

typedef long long ll; 

typedef struct {
    size_t l; 
    size_t r; 
} pair; 

typedef struct {
    size_t n;
    ll *items; 
} fw_tree; 


fw_tree *fw_create(size_t n)
{
    fw_tree *fw = malloc(sizeof(fw_tree));
    fw->n = n; 
    fw->items = calloc(sizeof(int8_t), (n+1));

    return fw;
}

fw_tree *fw_build(ll *items, size_t n)
{
    fw_tree *fw = malloc(sizeof(fw_tree));
    fw->n = n; 
    fw->items = calloc(sizeof(int8_t), (n+1));
    for (size_t i = 1; i <= n; i++) {
        fw->items[i] += items[i-1];
        size_t j = i + LSB(i);
        if (j <= n)
            fw->items[j] += fw->items[i];
    }

    return fw;
}

void fw_free(fw_tree *fw)
{
    free(fw->items);
    free(fw);
}

void fw_add(fw_tree *fw, size_t i, ll v)
{
    while (i <= fw->n) {
        fw->items[i] += v; 
        i += LSB(i);
    }
}

ll fw_sum(const fw_tree *fw, size_t i)
{
    ll sum = 0; 
    while (i > 0) {
        sum += fw->items[i];
        i -= LSB(i);
    }

    return sum;
}

/* Result(i) + Error(i) */

ll fw_range_sum_dynamic(const fw_tree* fw, size_t i, size_t j)
{
    return fw_sum(fw, j) - fw_sum(fw, i-1);
}

void fw_range_update(fw_tree *fw, fw_tree *err, size_t l, size_t r, ll v)
{
    fw_add(fw, l, v);
    fw_add(fw, r+1, v);
    fw_add(err, l, -v*(l-1));
    fw_add(err, r+1, v*r);
}

ll sum(const fw_tree *fw, const fw_tree *err, size_t i)
{
    return i*fw_sum(fw, i) + fw_sum(err, i);
}

int main(void)
{


    return 0;
}