#include <bits/stdc++.h>

using namespace std;
#define pii pair<int, int>
#define ll long long
#define endl '\n'

void solve()
{
    int n, m;
    cin >> n >> m;

    map<int, vector<pii>> e;

    for (int i = 1; i <= m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        e[c].push_back({u, v});
    }

    vector<ll> dp(n + 1, 0);

    for (auto &[c, es] : e)
    {
        map<int, ll> ndp;

        for (auto [u, v] : es)
        {
            ndp[u] = max(ndp[u], dp[v] + c);
            ndp[v] = max(ndp[v], dp[u] + c);
        }

        for (auto [u, val] : ndp)
            dp[u] = max(dp[u], val);
    }

    cout << *max_element(dp.begin(), dp.end()) << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        solve();
    }

    return 0;
}