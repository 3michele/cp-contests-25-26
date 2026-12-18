#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int l; 
    int r; 
    int idx; 
} pair; 

int n;

int cmp(const void *a_, const void *b_) 
{
    const pair *a = a_; 
    const pair *b = b_;

    int s = (int)sqrt((double)n);
    int a_l = a->l / s;
    int b_l = b->l / s;

    if (a_l < b_l)
        return -1; 
    else if (a_l > b_l)
        return 1; 
    else {
        if (a->r < b->r)
            return -1; 
        else if (a->r > b->r)
            return 1; 
        // Should not happen (same intervals should not be allowed)
        return 0;
    }
}

/*
    x is in [n-1].
*/
void add(int x, int *counters, int *state)
{

    *state -= x*counters[x]*counters[x];
    counters[x] += 1;
    *state += x*counters[x]*counters[x];
}

/*
    x is in [n-1].
*/
void dec(int x, int *counters, int *state) 
{
    *state -= x*counters[x]*counters[x];
    counters[x] -= 1;
    *state += x*counters[x]*counters[x];
}

int *compute_mo(const int *A, pair *Q, int q)
{
    int *res = malloc(sizeof(int) * q); 
    int *counters = malloc(sizeof(int) * n);
    memset(counters, 0, sizeof(int)*n);

    qsort(Q, q, sizeof(pair), cmp);

    int curr_l = 0; 
    int curr_r = -1; 
    int state = 0;
    
    for (int i = 0; i < q; i++) {
        int l = Q[i].l; 
        int r = Q[i].r; 

        while (l < curr_l) {
            curr_l -= 1; 
            add(A[curr_l], counters, &state);
        }

        while (l > curr_l) {
            dec(A[curr_l], counters, &state);
            curr_l += 1; 
        }

        while (r > curr_r) {
            curr_r += 1; 
            add(A[curr_r], counters, &state);
        }

        while (r < curr_r) {
            dec(A[curr_r], counters, &state);
            curr_r -= 1; 
        }

        res[Q[i].idx] = state;
    }

    free(counters);
    return res; 
}


int main(void) {
    n = 5;
    int A[] = {1, 2, 3, 5, 5};

    pair Q[3] = {
        {0, 2, 0},
        {1, 3, 1},
        {2, 4, 2}
    };

    int q = 3;
    int *ans = compute_mo(A, Q, q);

    for (int i = 0; i < q; i++)
        printf("Query %d: %d\n", i, ans[i]);    

    free(ans);
    return 0;
}