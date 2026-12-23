#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
const int N = 512;
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<vector<int>> g(n + 1, vector<int>(n + 1, 0));
    vector<vector<bool>> st(n + 1, vector<bool>(n + 1, false));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            cin >> g[i][j];

    vector<vector<int>> d(n + 1, vector<int>(n + 1, 1e9));
    queue<pii> q;
    q.push({1, 1});
    d[1][1] = 1;

    while (!q.empty())
    {
        auto [x, y] = q.front();
        st[x][y] = true;
        int now = d[x][y] + 1;
        q.pop();
        
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx < 1 || nx > n || ny < 1 || ny > n || st[nx][ny])
                continue;
            // 奇数
            if (now % 2 == 1 && g[nx][ny] > g[x][y])
            {
                st[nx][ny] = true;
                q.push({nx, ny});
                d[nx][ny] = min(d[nx][ny], d[x][y] + 1);
            }
            // 偶数
            if (now % 2 == 0 && g[nx][ny] < g[x][y])
            {
                st[nx][ny] = true;
                q.push({nx, ny});
                d[nx][ny] = min(d[nx][ny], d[x][y] + 1);
            }
        }
    }

    if (d[n][n] != 1e9)
        cout << d[n][n] << endl;
    else
        cout << -1 << endl;
    return 0;
}