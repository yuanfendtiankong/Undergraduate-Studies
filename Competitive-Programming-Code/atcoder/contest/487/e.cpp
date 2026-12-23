#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
ll mod = 998244353;
ll qpow(ll a, ll b, ll m)
{
    ll ans = 1;
    while (b)
    {
        if (b & 1)
            ans = (ans * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return ans;
}
ll gcd(ll a, ll b)
{
    return b ? gcd(b, a % b) : a;
}
ll solve(ll a)
{
    ll tmp = 1;
    ll ans = 0;
    while (1)
    {
        tmp = (10 * tmp) % a;
        ans++;

        if (tmp == 1)
            return ans;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll a, b, k;
    cin >> a >> b >> k;
    if (a % 2 == 0 || a % 5 == 0)
        cout << -1 << endl;
    else
    {
        ll da = solve(a);

        ll len = da * k;
        if (b % 2 != 0 && b % 5 != 0)
        {
            ll db = solve(b);
            ll q = db / gcd(da, db);

            if (q == 1)
            {
                cout << -1 << endl;
                return 0;
            }

            ll x = k + (k - 1) / (q - 1);
            len = da * x;
        }

        ll ans = qpow(10, len, mod) - 1;
        cout << ans << endl;
    }

    return 0;
}