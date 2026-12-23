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
    char mp[128][128];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> mp[i][j];

    int i, j;
    for (i = 1; i <= n; i++)
    {
        int cnt = 0;
        for (j = 1; j <= m; j++)
            if (mp[i][j] == 'x')
                cnt++;
        if (cnt == m)
        {
            cout << "Faucet " << i << endl;
            return 0;
        }
    }

    for (i = 1; i <= m; i++)
    {
        int cnt = 0;
        for (j = 1; j <= n; j++)
            if (mp[j][i] == 'x')
                cnt++;
        if (cnt == n)
        {
            cout << "Drain " << i << endl;
            return 0;
        }
    }
    return 0;
}