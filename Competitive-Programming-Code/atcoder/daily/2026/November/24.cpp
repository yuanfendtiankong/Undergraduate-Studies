// https: // atcoder.jp/contests/abc375/tasks/abc375_d
// D - ABA
// 11.24

#include <bits/stdc++.h>

using namespace std;
#define ll long long

void solve1()
{
    string str;
    cin >> str;
    vector<vector<ll>> cnt(27);

    ll ans = 0;
    for (int i = 0; i < str.size(); i++)
        cnt[str[i] - 'A' + 1].push_back(i);

    for (int i = 1; i <= 26; i++)
    {
        for (int j = 1; j < cnt[i].size(); j++)
        {
            ans = ans + (cnt[i][j] - cnt[i][j - 1]) * j * (cnt[i].size() - j);
        }
        ans = ans - (cnt[i].size() * (cnt[i].size() - 1)) / 2;
    }
    cout << ans << endl;
}
void solve2()
{
    string str;
    cin >> str;

    vector<vector<ll>> cnt(27);
    for (int i = 0; i < str.size(); i++)
        cnt[str[i] - 'A' + 1].push_back(i);

    ll ans = 0;
    for (int i = 1; i <= 26; i++)
    {
        ll num = 0, sum = 0;
        for (int j = 0; j < cnt[i].size(); j++)
        {
            ans += num * (cnt[i][j] - 1) - sum;
            num++;
            sum += cnt[i][j];
        }
    }
    cout << ans << endl;
}
void solve3()
{
    string str;
    cin >> str;

    vector<ll> num(26, 0);
    vector<ll> sum(26, 0);

    ll ans = 0;

    for (int i = 0; i < str.size(); i++)
    {
        int c = str[i] - 'A';

        ans += num[c] * (i - 1) - sum[c];

        num[c]++;
        sum[c] += i;
    }

    cout << ans << '\n';
}
void solve4()
{
    string str;
    cin >> str;
    vector<ll> num(26, 0);
    ll ans = 0;
    for (int i = 0; i < str.size(); i++)
    {
        int c = str[i] - 'A';
        ans += num[c] * (str.size() - i - 1);

        num[c]++;
    }
    cout << ans << endl;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve3();

    return 0;
}