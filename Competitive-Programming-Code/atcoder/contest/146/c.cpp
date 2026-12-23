// https://atcoder.jp/contests/abc146/tasks/abc146_c
// C - Buy an Integer
// 2026.12.11

#include <bits/stdc++.h>

using namespace std;
#define endl '\n'
#define ll long long
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll a, b, x;
    cin >> a >> b >> x;

    auto f = [&](ll num)
    {
        ll tmp = num, cnt = 0;
        while (tmp)
        {
            tmp /= 10;
            cnt++;
        }
        return a * num + b * cnt;
    };

    ll l = 0, r = 1e9;
    while (l < r)
    {
        ll mid = r - (r - l) / 2;
        if (f(mid) > x)
            r = mid - 1;
        else
            l = mid;
    }
    cout << l << endl;
    return 0;
}