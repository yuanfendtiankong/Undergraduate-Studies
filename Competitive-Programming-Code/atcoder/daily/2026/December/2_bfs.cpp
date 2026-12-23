// https://atcoder.jp/contests/abc351/tasks/abc351_d
// D - Grid and Magnet
// 2026.12.1
#include <bits/stdc++.h>

using namespace std;
#define pii pair<int, int>
const int N = 1024;
int n, m;
char g[N][N];
bool st[N][N];
vector<pii> tmp;
int dx[4] = {0, -1, 0, 1};
int dy[4] = {-1, 0, 1, 0};
bool isok(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int xx = x + dx[i], yy = y + dy[i];
        if (xx < 1 || xx > n || yy < 1 || yy > m)
            continue;
        if (g[xx][yy] == '#')
            return true;
    }
    return false;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> g[i][j];

    int ans = 0;
    queue<pii> q;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (g[i][j] == '#' || st[i][j])
                continue;
            if (isok(i, j))
            {
                ans = max(ans, 1);
                continue;
            }

            q.push({i, j});
            st[i][j] = true;
            int nans = 1;
            while (!q.empty())
            {
                auto [x, y] = q.front();
                q.pop();

                for (int k = 0; k < 4; k++)
                {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (nx < 1 || nx > n || ny < 1 || ny > m)
                        continue;
                    if (g[nx][ny] == '#' || st[nx][ny])
                        continue;

                    st[nx][ny] = true, nans++;
                    if (isok(nx, ny))
                        tmp.push_back({nx, ny});
                    else
                        q.push({nx, ny});
                }
            }
            ans = max(ans, nans);
            for (auto [x, y] : tmp)
                st[x][y] = false;
            tmp.clear();
        }
    }
    cout << ans << endl;

    return 0;
}