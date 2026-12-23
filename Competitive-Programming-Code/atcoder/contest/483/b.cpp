#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define pair <int, int> pii;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = i;

    for (int i = 0; i < q; i++)
    {
        int x;
        cin >> x;
        for (int j = 1; j <= x; j++)
            a[j] = -a[j];
        reverse(a.begin() + 1, a.begin() + x + 1);
    }

    for (int i = 1; i <= n; i++)
        cout << a[i] << endl;

    return 0;
}