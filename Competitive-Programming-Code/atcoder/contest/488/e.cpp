#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'

ll n, k;
vector<ll> a, b, q, tmp;
ll merge_sort(ll l, ll r)
{
    if (l >= r)
        return 0;
    ll mid = (l + r) / 2;
    ll ans = merge_sort(l, mid) + merge_sort(mid + 1, r);
    ll i = l, j = mid + 1, k = 0;

    while (i <= mid && j <= r)
    {
        if (q[i] <= q[j])
            tmp[k++] = q[i++];
        else
        {
            ans += (mid - i + 1);
            tmp[k++] = q[j++];
        }
    }

    while (i <= mid)
        tmp[k++] = q[i++];
    while (j <= r)
        tmp[k++] = q[j++];

    for (int i = l, j = 0; i <= r; i++, j++)
        q[i] = tmp[j];
    return ans;
}
ll cnt(ll mid)
{
    q[0] = 0;
    // 构造新数组
    for (int i = 1; i <= n; i++)
        b[i] = a[i] - mid;
    // 新数组的前缀和
    for (int i = 1; i <= n; i++)
        q[i] = q[i - 1] + b[i];

    ll ans = merge_sort(0, n);
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll mx = -1, mi = 2e9;
    cin >> n >> k;
    a.resize(n + 1);
    b.resize(n + 1);
    q.resize(n + 1, 0);
    tmp.resize(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        mx = max(mx, a[i]);
        mi = min(mi, a[i]);
    }

    ll l = mi, r = mx;
    while (l < r)
    {
        ll mid = r - (r - l) / 2;
        if (cnt(mid) < k)
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << endl;

    return 0;
}