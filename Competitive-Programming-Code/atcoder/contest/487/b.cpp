#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    double a, b;
    cin >> a >> b;
    double sum = 0;
    int cnt = 0;
    if (b >= 2 * a)
    {
        cout << -1 << endl;
        return 0;
    }
    while (cnt <= 10000000)
    {
        sum += a;
        cnt++;
        a /= 2;
        if (sum >= b)
        {
            cout << cnt << endl;
            return 0;
        }
    }
    cout << -1 << endl;

    return 0;
}