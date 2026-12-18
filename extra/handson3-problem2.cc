#include <bits/stdc++.h>

using namespace std;

int compute_1(const vector<pair<int, int>>& a)
{
    int n = a.size();
    vector<int>  dp(n, 0);

    dp[n-1] = 1; 
    int res = 1;
    for (int i = n-2; i >= 0; i--) {
        int m = 0;
        for (int j = i+1; j < n; j++) {
            if (a[i].second >= a[j].second)
                continue;
            m = m < dp[j] ? dp[j] : m;
        }
        dp[i] = 1 + m;
        res = res < dp[i] ? dp[i] : res;
    }
    return res;
}

int compute_2(vector<pair<int ,int>>& a)
{
    vector<int> tail; 
    int res = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int e = a[i].second;
        int l = 0; 
        int r = tail.size();

        while (l < r) {
            int p = l + ((r-l) >> 1);
            if (tail[p] < e)
                l = p+1;
            else 
                r = p;
        }
        if (l == (int)tail.size())
            tail.push_back(e);
        else 
            tail[l] = e;
        if (res < (int)tail.size())
            res = tail.size();
    }
    return res;
}

bool cmp(const pair<int, int>& a, const pair<int, int>& b)
{
    if (a.first == b.first)
        return a.second > b.second; 
    return a.first < b.first;
}

int main(void)
{
    fstream in, out; 
    in.open("input.txt", ios::in);
    out.open("output.txt", ios::out);

    int n; 
    in >> n;
    vector<pair<int, int>> a(n, {0, 0});
    for (int i = 0; i < n; i++)
        in >> a[i].first >> a[i].second;
    sort(a.begin(), a.end(), cmp);

    int res_1 = compute_1(a);
    int res_2 = compute_2(a);

    out << res_1 << "\n";
    out << res_2 << "\n";

    in.close();
    out.close();

    return 0;
}