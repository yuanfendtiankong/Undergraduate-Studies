#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<pii>> g(n + 1);

    for (int i = 1; i <= m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }

    queue<pii> q;
    int step = 0;
    q.push({1, -1});
    vector<int> col1(n + 1, -1);
    vector<int> col2(n + 1, -1);
    while (!q.empty())
    {
        int num = q.size();

        for (int i = 0; i < num; i++)
        {
            auto [u, c] = q.front();
            q.pop();

            if (u == n)
            {
                cout << step << endl;
                return 0;
            }

            for (auto [v, col] : g[u])
            {
                if (col == c)
                    continue;

                if (col1[v] == -1)
                {
                    col1[v] = col;
                    q.push({v, col});
                }
                else if (col1[v] != col && col2[v] == -1)
                {
                    col2[v] = col;
                    q.push({v, col});
                }
            }
        }
        step++;
    }

    cout << -1 << endl;
    return 0;
}