#include <bits/stdc++.h>

using namespace std;
#define endl "\n"
#define ll long long
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        char ch;
        cin >> ch;
        if (ch == 'A')
            cout << "Alpha ";
        if (ch == 'B')
            cout << "Bravo ";
        if (ch == 'C')
            cout << "Charlie ";
    }

    return 0;
}