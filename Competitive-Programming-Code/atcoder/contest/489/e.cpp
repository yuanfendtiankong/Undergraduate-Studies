#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>

const int N = 1e6 + 10;
int tr[N], n, m;
int lowbit(int x)
{
    return x & (-x);
}
void add(int x, int k)
{
    for (int i = x; i <= 2 * m; i += (lowbit(i)))
        tr[i] += k;
}
ll sum(int x)
{
    ll ans = 0;
    for (int i = x; i; i -= (lowbit(i)))
        ans += tr[i];
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    vector<pii> a, b;
    // a 区间是我们已经发过礼物的
    // b 区间是我们还需要发礼物的
    for (int i = 1; i <= n; i++)
    {
        int s, l;
        cin >> s >> l;
        a.push_back({s, s + l - 1});
        b.push_back({s + l, s + m - 1});
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    ll ans = 0, j = 0;

    for (auto &[bl, br] : b)
    {
        while (j < n && a[j].first <= bl)
        {
            add(a[j].second, 1);
            j++;
        }
        ans += (sum(m * 2) - sum(br - 1));
    }

    cout << ans << endl;
    return 0;
}