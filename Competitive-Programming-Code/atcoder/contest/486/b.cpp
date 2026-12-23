#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<int> ans(n);
    for (int i = 0; i < n; i++)
        cin >> ans[i];

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        for (int j = 0; j < n; j++)
            if (ans[j] == x)
            {
                ans[j] = y;
                break;
            }
    }
    sort(ans.begin(), ans.end());

    for (auto x : ans)
        cout << x << " ";
    cout << endl;

    return 0;
}