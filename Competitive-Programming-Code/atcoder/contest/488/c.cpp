#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, cnt = 0;
    string str;
    cin >> n >> str;
    str = " " + str;
    vector<int> pre(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == '1')
            pre[i] = 1, cnt++;
        pre[i] += pre[i - 1];
    }

    // cout << cnt << endl;
    // for (auto x : pre)
    //     cout << x << " ";
    // cout << endl;
    int ans = -1;
    for (int i = 1; i <= n - cnt + 1; i++)
    {
        int res = pre[i + cnt - 1] - pre[i - 1];
        ans = max(ans, res);
    }
    cout << cnt - ans << endl;

    return 0;
}