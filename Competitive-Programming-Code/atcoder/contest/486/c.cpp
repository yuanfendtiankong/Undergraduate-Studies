#include <bits/stdc++.h>

using namespace std;
#define endl "\n"
#define ll long long
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    string str;
    cin >> str;
    str = " " + str;

    int ans = 0, pos = -1;
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == 'o' && (i - k < 1 || str[i - k] == '.'))
            ans++;
    }
    cout << ans << endl;
    return 0;
}