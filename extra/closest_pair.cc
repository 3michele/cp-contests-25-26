#include <bits/stdc++.h>

using namespace std;

typedef long long ll; 

ll min_distance(vector<pair<ll,ll>> P, size_t n)
{
    auto lambda = [](const pair<ll, ll>& a, const pair<ll, ll>& b) -> bool {
        return a.first < b.first;
    };
    sort(P.begin(), P.end(), lambda);

    ll distance = LLONG_MAX;
    // (y,x), sorted wrt to x, in non-decreasing order. 
    set<pair<ll, ll>> S;
    size_t j = 0; 

    for (size_t i = 0; i < n; ++i) {
        pair<ll,ll> Q = P[i];

        ll sqrt_distance = ceil(sqrt(distance));
        while (sqrt_distance < Q.first - P[j].first) {
            S.erase({P[j].second, P[j].first});
            j++;
        }

        auto start = S.lower_bound({Q.second - sqrt_distance, Q.first}); 
        auto end = S.upper_bound({Q.second + sqrt_distance, Q.first});

        for (auto it = start; it != end; ++it) {
            ll dx = Q.first - it->second; 
            ll dy = Q.second - it->first; 
            distance = min(distance, 1LL*dx*dx + 1LL*dy*dy);
        }

        S.insert({Q.second, Q.first});
    }

    return distance; 
}


int main(void)
{
    vector<pair<ll,ll>> P = {{1, 2}, {2, 3}, {3, 4}, {5, 6}, {2, 1}};

    ll res = min_distance(P, P.size());
    printf("%lld\n", res);

    return 0;
}
