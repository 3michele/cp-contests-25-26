#include <bits/stdc++.h>

using namespace std;

int main(void)
{
    int n, d; 
    fstream in, out; 
    in.open("input.txt", std::ios_base::openmode::_S_in);
    out.open("output.txt", std::ios_base::openmode::_S_out);
    in >> n >> d;
    vector<vector<int>> p(n+1, vector<int>(d+1));
    // We just store prefix sums. 
    for (int i = 1; i <= n; i++) {
        p[i][0] = 0;
        for (int j = 1; j <= d; j++) {
            in >> p[i][j];
            p[i][j] += p[i][j-1];
        }
    }
    vector<int> dp(d+1, 0);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        vector<int> tmp(d+1, 0);
        for (int j = 1; j <= d; j++) {
            int m = 0; 
            for (int k = 1; k <= j; k++) {
                if (m < dp[j-k] + p[i][k])
                    m = dp[j-k] + p[i][k];
            }
            tmp[j] = max(m, dp[j]);
        }
        for (int j = 1; j <= d; j++)
            dp[j] = tmp[j];
    }
    out << dp[d] << "\n";
    in.close();
    out.close();

    return 0;
}