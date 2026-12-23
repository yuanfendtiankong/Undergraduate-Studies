// https://atcoder.jp/contests/abc381/tasks/abc381_d
// D - 1122 Substring
// 2026.12.04

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n + 2, 0);
    map<int, int> cnt;
    int ans = 0;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    for (int i = 1; i <= 2; i++)
    {
        int l = i;
        cnt.clear();
        for (int j = i; j + 1 <= n; j += 2)
        {
            if (a[j] != a[j + 1])
            {
                l = j + 2;
            }
            else
            {
                if (cnt.count(a[j]))
                    l = max(cnt[a[j]] + 2, l);
                cnt[a[j]] = j;
            }
            ans = max(ans, j - l + 2);
        }
    }
    cout << ans << endl;
    return 0;
}