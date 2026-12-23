#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> cnt(n + 1);
    vector<int> sum(n + 1);
    for (int i = 1; i <= m; i++)
    {
        int a, b;
        cin >> a >> b;
        cnt[a].push_back(b);
        sum[a]++;
    }

    pair<int, int> ans = {-1, -1};
    for (int i = 1; i <= n; i++)
    {
        if (ans.first == -1 || sum[i] > sum[ans.first])
        {
            ans.second = ans.first;
            ans.first = i;
        }
        else if (ans.second == -1 || sum[i] > sum[ans.second])
            ans.second = i;
    }
    for (int i = 1; i <= n; i++)
    {
        int res = -1;
        if (ans.first == i)
            res = ans.second;
        else
            res = ans.first;
        
        for (int j = 0; j < cnt[i].size(); j++)
        {
            sum[cnt[i][j]]++;
            if (sum[cnt[i][j]] > sum[res] || (sum[cnt[i][j]] == sum[res] && cnt[i][j] < res))
                res = cnt[i][j];
        }
        cout << res << endl;
        for (auto x : cnt[i])
            sum[x]--;
    }
    return 0;
}