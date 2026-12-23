// https://atcoder.jp/contests/abc360/tasks/abc360_d
// D - Ghost Ants
// 2026/11/23
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n, t;
    cin >> n >> t;
    string str;
    cin >> str;
    vector<ll> a, b;
    for (int i = 1; i <= n; i++)
    {
        ll x;
        cin >> x;
        if (str[i - 1] == '0')
            a.push_back(x);
        else
            b.push_back(x);
    }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    ll ans = 0;
    for (int i = 0; i < b.size(); i++)
    {
        auto L = upper_bound(a.begin(), a.end(), b[i]);
        auto R = upper_bound(a.begin(), a.end(), b[i] + 2 * t);

        ans += (R - L);
    }

    cout << ans << endl;

    return 0;
}