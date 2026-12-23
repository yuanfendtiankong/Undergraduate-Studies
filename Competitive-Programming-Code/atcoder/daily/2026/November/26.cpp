// https://atcoder.jp/contests/abc323/tasks/abc323_d
// D - Merge Slimes（史莱姆合并）
// 2026.11.26

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>

void solve()
{
    int n;
    cin >> n;
    map<ll, ll> cnt;
    for (int i = 0; i < n; i++)
    {
        ll s, c;
        cin >> s >> c;
        ll cc = 0, num = s;
        while (num % 2 == 0)
            cc++, num /= 2;
        cnt[num] += (1ll << cc) * c;
    }
    ll ans = 0;
    for (auto [x, y] : cnt)
        ans += __builtin_popcountll(y);

    cout << ans << endl;
}
void solve2()
{
    int n;
    cin >> n;
    map<ll, ll> cnt;
    ll ans = 0;
    for (int i = 0; i < n; i++)
    {
        ll s, c;
        cin >> s >> c;
        cnt.insert({s, c});
    }

    for (auto x : cnt)
    {
        if (x.second >= 2)
            cnt[x.first * 2] += x.second / 2;
        ans += x.second % 2;
    }
    cout << ans << endl;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    solve();
    return 0;
}
