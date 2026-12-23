// https://atcoder.jp/contests/abc432/tasks/abc432_e
// E - Clamp
// 2026.12.22

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
const int N = 1e6 + 10;
ll sum[N + 10], cnt[N + 10], n, q;
int lowbit(ll x)
{
    return x & (-x);
}
void add(ll tr[], ll x, ll k)
{
    for (int i = x; i <= N; i += (lowbit(i)))
        tr[i] += k;
}
ll get_sum(ll tr[], ll x)
{
    ll ans = 0;
    for (int i = x; i; i -= (lowbit(i)))
        ans += tr[i];
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        add(cnt, a[i] + 1, 1);
        add(sum, a[i] + 1, a[i]);
    }

    for (int i = 1; i <= q; i++)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x, y;
            cin >> x >> y;
            add(cnt, a[x] + 1, -1);
            add(cnt, y + 1, 1);
            add(sum, a[x] + 1, -a[x]);
            add(sum, y + 1, y);
            a[x] = y;
        }
        else
        {
            int l, r;
            cin >> l >> r;
            ll ans = 0;
            if (l >= r)
                ans = n * l;
            else
            {
                ans += get_sum(cnt, l) * l;
                ans += get_sum(sum, r + 1) - get_sum(sum, l);
                ans += (get_sum(cnt, N) - get_sum(cnt, r + 1)) * r;
            }

            cout << ans << endl;
        }
    }
    return 0;
}