// https://atcoder.jp/contests/abc307/tasks/abc307_e
// E - Distinct Adjacent
// 2026.12.01

#include <bits/stdc++.h>

using namespace std;
#define ll long long
const int mod = 998244353;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;

    vector<vector<ll>> dp(n + 1, vector<ll>(2, 0));
    dp[1][1] = 0;
    dp[1][0] = m;

    for (int i = 2; i <= n; i++)
    {
        dp[i][0] = dp[i - 1][1];
        dp[i][1] = (dp[i - 1][0] * (m - 1) % mod + dp[i - 1][1] * (m - 2) % mod) % mod;
    }

    cout << dp[n][1] << endl;

    return 0;
}