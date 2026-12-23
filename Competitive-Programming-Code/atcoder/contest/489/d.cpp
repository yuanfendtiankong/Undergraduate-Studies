#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> a(n + 1), d(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        d[a[i]]++;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (d[i] == 0)
            q.push(i);

    int ans = 0;
    while (q.size())
    {
        ans++;
        auto x = q.front();
        q.pop();
        d[a[x]]--;
        if (!d[a[x]])
            q.push(a[x]);
    }
    cout << n - ans << endl;
    return 0;
}