// https://atcoder.jp/contests/abc346/tasks/abc346_d
// D - Gomamayo Sequence
// 2026.11.26

#include <bits/stdc++.h>

using namespace std;
#define endl '\n'
#define ll long long
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    string str;
    cin >> str;
    vector<ll> c(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> c[i];
    str = " " + str;
    // qa 0101010 qb 10101010
    vector<ll> qa(n + 1, 0);
    vector<ll> qb(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (str[i] - '0' != i % 2)
            qb[i] = qb[i - 1] + c[i];
        else
            qb[i] = qb[i - 1];
        if (str[i] - '0' != (i + 1) % 2)
            qa[i] = qa[i - 1] + c[i];
        else
            qa[i] = qa[i - 1];
    }

    ll ans = 1e18;
    // ans1 :00
    // ans2 :11
    for (int i = 1; i < n; i++)
    {
        ll ans1 = 0, ans2 = 0;
        if (i % 2 == 1)
        {
            ans1 = qa[i] + qb[n] - qb[i + 1];
            if (str[i + 1] != '0')
                ans1 += c[i + 1];
            ans2 = qb[i] + qa[n] - qa[i + 1];
            if (str[i + 1] != '1')
                ans2 += c[i + 1];
        }
        else
        {
            ans1 = qb[i] + qa[n] - qa[i + 1];
            if (str[i + 1] != '0')
                ans1 += c[i + 1];
            ans2 = qa[i] + qb[n] - qb[i + 1];
            if (str[i + 1] != '1')
                ans2 += c[i + 1];
        }
        ans = min({ans, ans1, ans2});
    }
    cout << ans << endl;
    return 0;
}