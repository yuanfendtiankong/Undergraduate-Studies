#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s, t, u;
    cin >> s >> t >> u;

    if (s.find(u[0]) != string::npos && t.find(u[1]) != string::npos )
        cout << "Yes" << endl;
    else
        cout << "No" << endl;

    return 0;
}