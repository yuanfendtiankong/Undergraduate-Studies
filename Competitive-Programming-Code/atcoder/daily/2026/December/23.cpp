// https://atcoder.jp/contests/abc364/tasks/abc364_d
// D - K-th Nearest
// 2026.12.23

#include <bits/stdc++.h>

using namespace std;
#define endl '\n'
int n, q;
vector<int> a;
int check(int pos, int mid)
{
    int L = pos - mid, R = pos + mid;
    int numL = lower_bound(a.begin() + 1, a.end(), L) - (a.begin() + 1); // >=L
    int numR = upper_bound(a.begin() + 1, a.end(), R) - a.begin();       // >R
    return numR - numL - 1;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;
    a.resize(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    sort(a.begin() + 1, a.end());

    for (int i = 1; i <= q; i++)
    {
        int b, k;
        cin >> b >> k;
        int l = 0, r = 1e9;
        while (l < r)
        {
            int mid = l + (r - l) / 2;
            if (check(b, mid) >= k)
                r = mid;
            else
                l = mid + 1;
        }
        cout << l << endl;
    }

    return 0;
}