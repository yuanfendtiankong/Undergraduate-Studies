#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    vector<int> l, r;
    for (int i = 0; i < n; i++)
    {
        int a, b;
        cin >> a >> b;
        l.push_back(a);
        r.push_back(b);
    }
    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    for (int i = 1; i <= q; i++)
    {
        int L, R;
        cin >> L >> R;
        int num = 0;
        int e = lower_bound(l.begin(), l.end(), R) - l.begin();
        int b = upper_bound(r.begin(), r.end(), L) - r.begin();

        cout << n - (e - b) << endl;
    }

    return 0;
}