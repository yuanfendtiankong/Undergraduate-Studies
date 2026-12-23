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
    vector<pair<int, int>> pos;
    for (int i = 1; i <= n; i++)
        cin >> c[i];

    vector<int> ans(n + 1);
    int l = 1;
    while (l <= n)
    {
        int r = l;
        while (r < n && c[r + 1] == c[l])
            r++;
        for (int i = l; i <= r; i++)
        {
            if (l == 1)
                ans[i] = r + 1 - i;
            else if (r == n)
                ans[i] = i - l + 1;
            else
                ans[i] = min(i - l + 1, r - i + 1);
        }
        l = r + 1;
    }
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";

    return 0;
}