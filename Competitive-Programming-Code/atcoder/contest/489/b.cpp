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
    map<pii, int> cnt;
    for (int i = 1; i <= m; i++)
    {
        int a, b;
        cin >> a >> b;
        cnt[{min(a, b), max(a, b)}]++;
    }
    cout << cnt.size() << endl;

    return 0;
}