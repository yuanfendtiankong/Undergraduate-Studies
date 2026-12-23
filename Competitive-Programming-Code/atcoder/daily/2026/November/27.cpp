// https://atcoder.jp/contests/abc346/tasks/abc346_e
// E - Paint
// 2026/11/27

#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, M;
    cin >> H >> W >> M;
    vector<bool> fh(H + 8, false);
    vector<bool> fw(W + 8, false);
    vector<tuple<int, int, int>> op(M + 8);
    for (int i = 1; i <= M; i++)
    {
        int t, a, x;
        cin >> t >> a >> x;
        op[i] = {t, a, x};
    }
    map<int, ll> cnt;
    ll h = 0, w = 0;
    for (int i = M; i >= 1; i--)
    {
        auto [t, a, x] = op[i];
        if (t == 1)
        {
            if (!fh[a])
            {
                h++;
                if (W - w)
                    cnt[x] += (W - w);
                fh[a] = true;
            }
        }
        else
        {
            if (!fw[a])
            {
                w++;
                if (H - h)
                    cnt[x] += (H - h);
                fw[a] = true;
            }
        }
    }
    if (H * W - W * h - w * H + h * w)
        cnt[0] += (H * W - W * h - w * H + h * w);

    cout << cnt.size() << endl;
    for (auto [x, y] : cnt)
        cout << x << " " << y << endl;

    return 0;
}