#include <bits/stdc++.h>

using namespace std;

size_t n, q; 
size_t len; 

vector<deque<int>> preprocessing(vector<int>& a)
{
    len = (int)ceil(sqrt(a.size()));
    vector<deque<int>> res(len);
    for (size_t b = 0; b < len; b++) {
        for (size_t i = len*b; i < (b+1)*len; i++) {
            res[b].push_back(a[i]);
        }
    }

    return res;
}

// Since, as it is currently implemented, .at(i) has constant complexity, then the whole function is O(1).
int compute_pos(vector<deque<int>>& S, size_t pos) 
{
    size_t bucket = (size_t)floor(pos / len);
    return S[bucket].at(pos % len);
}

// O(sqrt(n)) + O(sqrt(n)) + O(1) + ... + O(1) = O(sqrt(n))
void compute_move(vector<deque<int>>& S, size_t x, size_t y) 
{
    size_t bucket_x = (size_t)floor(x / len);
    size_t bucket_y = (size_t)floor(y / len);

    // O(sqrt(n))
    size_t size_x = S[bucket_x].size();
    int elem = 0;
    for (size_t i = 0; i < size_x; i++) {
        int front = S[bucket_x].front();
        S[bucket_x].pop_front();

        if (i == x % len) {
            elem = front;
            continue;
        }
        S[bucket_x].push_back(front);
    }

    // O(sqrt(n))
    size_t size_y = S[bucket_y].size();
    for (size_t i = 0; i < size_y; i++) {
        int front = S[bucket_y].front();
        S[bucket_y].pop_front();
        S[bucket_y].push_back(front);
        if (bucket_y*len + i == x) {
            S[bucket_y].push_back(elem);
        }
    }

    size_t size_y = S[bucket_y].size();

    if (bucket_x == bucket_y)
        return;

    // O(sqrt(n))
    if (bucket_x < bucket_y) {
        for (size_t i = bucket_x; i < bucket_y; i++) {
            int top = S[i+1].front();
            S[i+1].pop_front();
            S[i].push_back(top);
        }
    } else {
        for (size_t i = bucket_x; i > bucket_y; i--) {
            int back = S[i-1].back();
            S[i-1].pop_back();
            S[i].push_front(back);
        }
    }
}

int main(void) 
{
    scanf("%zu %zu", &n, &q);
    vector<int> a(n, 0); 

    for(size_t i = 0; i < n; i++)
        scanf("%d", &a[i]);
    
    vector<deque<int>> res = preprocessing(a);

    while (q--) {
        int type = 0;
        scanf("%d", &type);
        if (type) {
            size_t pos; 
            cin >> pos; 
            int x = compute_pos(res, pos);
            printf("%d\n", x);
        } else {
            size_t x, y;
            cin >> x >> y;
            compute_move(res, x, y);
        }
    }

    return 0;
}