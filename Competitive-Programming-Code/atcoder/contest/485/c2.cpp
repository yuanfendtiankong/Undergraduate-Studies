#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> c(n + 1);
    vector<int> pos;
    vector<int> ans(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> c[i];
    for (int i = 1; i < n; i++)
        if (c[i] != c[i + 1])
            pos.push_back(i);

    for (int i = 1; i <= n; i++)
    {
        int R = lower_bound(pos.begin(), pos.end(), i) - pos.begin();
        int L = 0;
        if (R == 0)
            ans[i] = pos[R] + 1 - i;
        else if (R == pos.size())
            ans[i] = i - pos[R - 1];
        else
            ans[i] = min(pos[R] + 1 - i, i - pos[R - 1]);
    }
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";

    return 0;
}