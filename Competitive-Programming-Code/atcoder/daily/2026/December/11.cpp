// https://atcoder.jp/contests/abc341/tasks/abc341_d
// D - Only one of two
// 2026.12.10

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n, m, k;
    cin >> n >> m >> k;
    ll LCM = lcm(n, m);

    auto f = [&](ll num)
    {
        return num / n + num / m - 2 * (num / LCM);
    };

    ll l = 1, r = 2e18;
    while (l < r)
    {
        ll mid = l + (r - l) / 2;
        if (f(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << endl;

    return 0;
}