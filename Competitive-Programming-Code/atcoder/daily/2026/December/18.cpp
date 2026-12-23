// https://atcoder.jp/contests/abc365/tasks/abc365_d
// D - AtCoder Janken 3
//  2026.12.18

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
int solve(int x)
{
    return (x + 1) % 3;
}
int change(char x)
{
    map<char, int> cnt;
    cnt['S'] = 0;
    cnt['R'] = 1;
    cnt['P'] = 2;
    return cnt[x];
}
void SOLVE()
{
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = change(s[i]);

    vector<vector<int>> dp(n + 1, vector<int>(3, -1e9));

    dp[1][a[1]] = 0;
    dp[1][(a[1] + 1) % 3] = 1;
    for (int i = 2; i <= n; i++)
    {
        int w = (a[i] + 1) % 3;
        int e = a[i];

        dp[i][w] = max(dp[i - 1][(w + 1) % 3], dp[i - 1][(w + 2) % 3]) + 1;
        dp[i][e] = max(dp[i - 1][(e + 1) % 3], dp[i - 1][(e + 2) % 3]);
    }

    int ans = max(dp[n][1], dp[n][0]);
    cout << max(ans, dp[n][2]) << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    SOLVE();
    return 0;

    int n;
    cin >> n;
    string s;
    cin >> s;
    s = " " + s;
    vector<int> str(n + 1);
    for (int i = 1; i <= n; i++)
        str[i] = change(s[i]);

    vector<vector<int>> dp(n + 1, vector<int>(3, 0));
    int ans = 0;
    dp[1][solve(str[1])] = 1;
    dp[1][str[1]] = 0;
    for (int i = 2; i <= n; i++)
    {
        if (str[i] == str[i - 1])
        {
            dp[i][solve(str[i])] = dp[i - 1][str[i - 1]] + 1;
            dp[i][str[i]] = dp[i - 1][solve(str[i - 1])];
        }
        else if (str[i] == solve(str[i - 1]))
        {
            dp[i][solve(str[i])] = max(dp[i - 1][str[i - 1]], dp[i - 1][solve(str[i - 1])]) + 1;
            dp[i][str[i]] = dp[i - 1][str[i - 1]];
        }
        else
        {
            dp[i][solve(str[i])] = dp[i - 1][solve(str[i - 1])] + 1;
            dp[i][str[i]] = max(dp[i - 1][solve(str[i - 1])], dp[i - 1][str[i - 1]]);
        }
    }
    ans = max(dp[n][str[n]], dp[n][solve(str[n])]);

    cout << ans << endl;
    return 0;
}