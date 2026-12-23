#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define pii pair<int, int>
#define endl '\n'
const int N = 2e5 + 10;
int p[N], d[N], len[N];
int find(int x)
{
    if (x != p[x])
    {
        int tmp = find(p[x]);
        d[x] += d[p[x]];
        p[x] = tmp;
    }
    return p[x];
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i <= n; i++)
        p[i] = i;
    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        if (i == find(x))
        {
            len[i] = d[x] + 1;
        }
        else
        {
            p[i] = find(x);
            d[i] = d[x] + 1;
        }
    }

    map<pii, int> cnt;
    for (int i = 1; i <= n; i++)
    {
        int x = find(i);
        cnt[{x, d[i] % len[x]}]++;
    }

    ll ans = 0;
    for (auto [x, y] : cnt)
    {
        ans += 1ll * (y - 1) * y / 2;
    }
    cout << ans << endl;

    return 0;
}
