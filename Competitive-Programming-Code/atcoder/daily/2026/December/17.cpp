// https://atcoder.jp/contests/abc389/tasks/abc389_e
// E - Square Price
// 2026.12.17

#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define pii pair<int, int>
#define endl '\n'
const int N = 2e5 + 10;
ll n, m, ans, tmp;
ll p[N];
ll check(ll mid)
{
    tmp = 0;
    ll sum = 0;
    for (int i = 1; i <= n; i++)
    {
        ll k = (mid + p[i]) / (2 * p[i]);

        if ((__int128)k * k * p[i] + sum > m)
            return m + 1;

        // if (k > 0 && k > (m - sum) / (k * p[i]))
        //     return m + 1;
        sum += k * k * p[i];
        tmp += k;
    }

    return sum;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> p[i];

    ll l = 0, r = m;
    while (l < r)
    {
        ll mid = r - (r - l) / 2;
        if (check(mid) <= m)
        {
            l = mid;
            ans = max(ans, tmp);
        }
        else
            r = mid - 1;
    }
    ll res = ans + (m - check(l)) / (l + 1);

    cout << res << endl;
    return 0;
}