#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
const int N = 6001;
ll dp[N][N];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> l(n + 1);
    vector<int> p(n + 1);

    for (int i = 1; i <= n; i++)
        cin >> l[i] >> p[i];

    memset(dp, 0x3f, sizeof(dp));
    dp[0][0] = 0;
    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            dp[i][j] = min(dp[i][j], dp[i - 1][j]);
            if (1 + j >= l[i])
                dp[i][j + 1] = min(dp[i][j + 1], dp[i - 1][j] + p[i]);
        }
    }

    ll ans = 1e18;
    for (int j = 0; j <= n - 1; j++)
        if (1 + j >= l[n])
            ans = min(ans, dp[n - 1][j] + p[n]);
    cout << (ans == 1e18 ? -1 : ans) << endl;

    return 0;
}