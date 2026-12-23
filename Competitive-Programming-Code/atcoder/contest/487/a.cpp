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
    if (a * 2.54 < b)
        cout << "B" << endl;
    else
        cout << "A" << endl;
    return 0;
}