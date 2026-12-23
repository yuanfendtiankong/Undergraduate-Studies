// https://atcoder.jp/contests/abc367/tasks/abc367_d
// D - Pedometer
// 2026.12.9

#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<ll> a(2 * n + 2, 0), pre(2 * n + 2, 0);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int i = 1; i <= n * 2; i++)
        pre[i + 1] = pre[i] + a[i];

    vector<ll> cnt(m, 0);
    for (int i = 2; i <= n; i++)
        cnt[pre[i] % m]++;

    ll ans = 0;
    for (int i = 1; i <= n; i++)
    {
        ans += cnt[pre[i] % m];

        cnt[pre[i + 1] % m]--;
        cnt[pre[i + n] % m]++;
    }

    cout << ans << endl;

    return 0;
}

/*
今日反思：最近做dp做魔怔了，看到一个题目就去思考dp了，但是实际上不需要
pre[t] - pre[s] = 0 mod m
pre[t] mod m = pre[s] mod m
同余问题的转化

1. 问题的转化能力有待提高，这题考虑我们的前缀数组 mod m 然后去寻找相同余数，而不是维护我们的相对距离 mod m 的余数
2. 环的问题可以使用数组加倍来处理，会简单很多
3. 对于我们处理一个固定点，候选点变动的问题，可以考虑我们的滑动窗口，每次只去修改我们的窗口头和尾

总结：

 当枚举的对象太多时，思考能不能直接统计数量

 当直接判断比较麻烦时，思考能不能换一种判断方式

 当维护信息很麻烦时，思考是不是维护错了东西

 当特殊情况不好处理时，思考能不能改变数据的形式

 当相邻两次计算很相似时，思考能不能复用之前的结果
*/