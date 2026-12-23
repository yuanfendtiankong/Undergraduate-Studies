#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    string str;
    set<char> ans;
    cin >> str;
    for (auto x : str)
        ans.emplace(x);
    for (auto x : ans)
        cout << x;

    return 0;
}