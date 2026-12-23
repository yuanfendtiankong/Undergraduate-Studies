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
    vector<int> qa(n + 1, 0), qb(n + 1, 0), qc(n + 1, 0);
    vector<int> sa(n + 2, 0), sb(n + 2, 0), sc(n + 2, 0);
    string str;
    cin >> str;
    str = " " + str;
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == 'A')
            qa[i] = qa[i - 1] + 1;
        else
            qa[i] = qa[i - 1];
        if (str[i] == 'B')
            qb[i] = qb[i - 1] + 1;
        else
            qb[i] = qb[i - 1];
        if (str[i] == 'C')
            qc[i] = qc[i - 1] + 1;
        else
            qc[i] = qc[i - 1];
    }

    for (int i = n; i >= 1; i--)
    {
        if (str[i] == 'A')
            sa[i] = sa[i + 1] + 1;
        else
            sa[i] = sa[i + 1];
        if (str[i] == 'B')
            sb[i] = sb[i + 1] + 1;
        else
            sb[i] = sb[i + 1];
        if (str[i] == 'C')
            sc[i] = sc[i + 1] + 1;
        else
            sc[i] = sc[i + 1];
    }

    int posr = -1;
    for (int i = n; i >= 1; i--)
    {
        if (sa[i] > 0 && sb[i] > 0 && sc[i] > 0)
        {
            posr = i - 1;
            break;
        }
    }
    ll ans = 0;
    for (int i = 1; i <= n - 2; i++)
    {
        if (qa[i] == 0 || qb[i] == 0 || qc[i] == 0)
            continue;
        int a = lower_bound(qa.begin() + i, qa.end(), qa[i] + 1) - qa.begin();
        int b = lower_bound(qb.begin() + i, qb.end(), qb[i] + 1) - qb.begin();
        int c = lower_bound(qc.begin() + i, qc.end(), qc[i] + 1) - qc.begin();
        int posl = max({a, b, c});
        if (posl <= posr)
            ans += posr - posl + 1;
    }
    cout << ans << endl;

    return 0;
}