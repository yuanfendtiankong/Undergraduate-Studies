#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;

    map<pii, bool> S, T;
    vector<pii> s(n), t(m);
    for (int i = 0; i < n; i++)
    {
        cin >> s[i].first >> s[i].second;
        S[s[i]] = true;
    }
    for (int i = 0; i < m; i++)
    {
        cin >> t[i].first >> t[i].second;
        T[t[i]] = true;
    }
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    set<pii> cnt;
    int x1 = t[0].first - s[0].first;
    int y1 = t[0].second - s[0].second;
    int x2 = t[m - 1].first - s[n - 1].first;
    int y2 = t[m - 1].second - s[n - 1].second;
    cnt.insert({x1, y1});
    cnt.insert({x2, y2});

    set<pii> nn;
    for (int i = 0; i < n; i++)
    {
        auto [x, y] = s[i];
        nn.insert({x + x1, y + y1});
        nn.insert({x + x2, y + y2});
    }

    for (auto a : T)
    {
        auto pos = a.first;
        if (nn.count(pos) == 0)
        {
            cout << -1 << endl;
            return 0;
        }
    }
    for (auto a : nn)
    {
        if (T.count(a) == 0)
        {
            cout << -1 << endl;
            return 0;
        }
    }

    cout << cnt.size() << endl;
    for (auto x : cnt)
        cout << x.first << " " << x.second << endl;

    return 0;
}