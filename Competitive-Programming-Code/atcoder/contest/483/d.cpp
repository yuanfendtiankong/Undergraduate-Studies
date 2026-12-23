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
    vector<ll> a(n + 1), qa(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        qa[i] = qa[i - 1] + a[i];
    }
    vector<ll> smx(n + 1), smn(n + 1);
    vector<ll> emx(n + 1), emn(n + 1);

    for (int i = 1; i <= n; i++)
    {
        smx[i] = max(smx[i - 1], qa[i]);
        smn[i] = min(smn[i - 1], qa[i]);
    }

    emx[n] = emn[n] = qa[n];
    for (int i = n - 1; i >= 0; i--)
    {
        emx[i] = max(emx[i + 1], qa[i]);
        emn[i] = min(emn[i + 1], qa[i]);
    }

    ll ans = smx[n] - smn[n] + 1;
    for (int i = 1; i <= n; i++)
    {
        ll l = min(smn[i - 1], emn[i] - 2 * a[i]);
        ll r = max(smx[i - 1], emx[i] - 2 * a[i]);
        ans = max(ans, r - l + 1);
    }

    cout << ans << endl;
    return 0;
}
