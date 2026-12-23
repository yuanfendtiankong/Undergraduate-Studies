// https://atcoder.jp/contests/abc331/tasks/abc331_e
// E - Set Meal
// 2026.12.3

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<ll, ll>
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m, l;
    cin >> n >> m >> l;
    vector<ll> a(n + 1);
    vector<pii> b(m);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 0; i < m; i++)
    {
        cin >> b[i].first;
        b[i].second = i + 1;
    }
    sort(b.rbegin(), b.rend());
    vector<set<int>> st(n + 1);
    for (int i = 1; i <= l; i++)
    {
        int c, d;
        cin >> c >> d;
        st[c].insert(d);
    }

    ll ans = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (!st[i].count(b[j].second))
            {
                ans = max(ans, a[i] + b[j].first);
                break;
            }
        }
    }
    cout << ans << endl;
    return 0;
}