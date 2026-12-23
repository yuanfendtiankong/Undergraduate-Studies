// https://atcoder.jp/contests/abc344/tasks/abc344_d
// D - String Bags
// 2026.11.30

#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    string str;
    cin >> str;
    int n;
    cin >> n;
    vector<vector<string>> s(n + 1);
    for (int i = 1; i <= n; i++)
    {
        int num;
        cin >> num;
        for (int j = 1; j <= num; j++)
        {
            string tmp;
            cin >> tmp;
            s[i].push_back(tmp);
        }
    }

    vector<vector<int>> dp(128, vector<int>(128, 1e9));
    dp[0][0] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= str.size(); j++)
        {
            for (int k = 0; k < s[i].size(); k++)
            {
                int len = s[i][k].size();
                dp[i][j] = min(dp[i][j], dp[i - 1][j]);
                if (j - len >= 0 && str.substr(j - len, len) == s[i][k])
                    dp[i][j] = min(dp[i - 1][j - len] + 1, dp[i][j]);
            }
        }
    }
    if (dp[n][str.size()] != 1e9)
        cout << dp[n][str.size()] << endl;
    else
        cout << -1 << endl;

    return 0;
}
