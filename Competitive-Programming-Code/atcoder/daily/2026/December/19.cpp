// https://atcoder.jp/contests/abc371/tasks/abc371_e
// E - I Hate Sigma Problems
// 2026.12.19

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    vector<ll> sum(n + 1);
    vector<vector<int>> pos(n + 1);
    set<int> cnt;

    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        cnt.insert(a[i]);
        sum[1] += cnt.size();
        pos[a[i]].push_back(i);
    }

    ll ans = sum[1];
    for (int i = 2; i <= n; i++)
    {
        auto &v = pos[a[i - 1]];
        auto it = lower_bound(v.begin(), v.end(), i);
        int nex = (it == v.end() ? n + 1 : *it);

        sum[i] = sum[i - 1] - (n - i + 2) + (n + 1 - nex);
        ans += sum[i];
    }
    cout << ans << endl;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    vector<ll> sum(n + 1, 0);
    vector<vector<int>> pos(n + 1);

    set<int> cnt;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        cnt.insert(a[i]);
        sum[1] += cnt.size();
        pos[a[i]].push_back(i);
    }

    ll ans = sum[1];
    for (int i = 2; i <= n; i++)
    {
        if (a[i] == a[i - 1])
            sum[i] = sum[i - 1] - 1;
        else
        {
            auto nex = lower_bound(pos[a[i - 1]].begin(), pos[a[i - 1]].end(), i);
            if (nex == pos[a[i - 1]].end())
                sum[i] = sum[i - 1] - (n - i + 2);
            else
                sum[i] = sum[i - 1] - (n - i + 2) + (n + 1 - *nex);
        }
        ans += sum[i];
    }

    cout << ans << endl;
    return 0;
}